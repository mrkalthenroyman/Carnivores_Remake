#!/usr/bin/env bash
set -euo pipefail

sdk="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-}}"
ndk="$sdk/ndk/27.2.12479018"
adb="$sdk/platform-tools/adb"
emulator="$sdk/emulator/emulator"
avdmanager="$sdk/cmdline-tools/latest/bin/avdmanager"
root="$(cd "$(dirname "$0")/.." && pwd)"
work="$RUNNER_TEMP/android-audio-$API"
mkdir -p "$work/avd"
export ANDROID_AVD_HOME="$work/avd"
export ANDROID_EMULATOR_USE_SYSTEM_LIBS=1
export PATH="$sdk/platform-tools:$sdk/emulator:$PATH"
pid=""
capture_pid=""
cleanup() {
  status=$?
  if [[ -n "$capture_pid" ]]; then
    kill "$capture_pid" 2>/dev/null || true
    wait "$capture_pid" 2>/dev/null || true
  fi
  if [[ -n "$pid" ]]; then
    kill "$pid" 2>/dev/null || true
    wait "$pid" 2>/dev/null || true
  fi
  if (( status != 0 )) && [[ -f "$work/emulator.log" ]]; then
    echo "Emulator log tail:"
    tail -n 80 "$work/emulator.log" || true
  fi
}
trap cleanup EXIT

pulseaudio --start --exit-idle-time=-1
pactl load-module module-null-sink sink_name=ci_audio
pactl set-default-sink ci_audio
pactl info

cmake -S "$root" -B "$work/build" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$ndk/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI="$ABI" -DANDROID_PLATFORM=android-26 \
  -DANDROID_STL=c++_static -DANDROID_SUPPORT_FLEXIBLE_PAGE_SIZES=ON
cmake --build "$work/build" --parallel 2
tool="$ndk/toolchains/llvm/prebuilt/linux-x86_64/bin"
case "$ABI" in
  x86) target=i686-linux-android ;;
  x86_64) target=x86_64-linux-android ;;
  *) echo "Unsupported ABI: $ABI"; exit 1 ;;
esac
"$tool/clang" --target="${target}26" -std=c11 -O2 \
  "$root/android-ci/aaudio_smoke.c" -laaudio -lm -o "$work/aaudio_smoke"
"$tool/llvm-readelf" -h "$work/build/native_audio_tests" | grep -E 'Class:|Machine:'

printf 'no\n' | "$avdmanager" create avd --force --name audio-ci --package "$IMAGE"
"$emulator" -avd audio-ci -no-window -no-snapshot -no-boot-anim \
  -no-metrics -accel on -gpu swiftshader >"$work/emulator.log" 2>&1 &
pid=$!
timeout 300 "$adb" wait-for-device
booted=0
for i in $(seq 1 120); do
  if ! kill -0 "$pid" 2>/dev/null; then echo "Emulator exited"; exit 1; fi
  if [[ "$("$adb" shell getprop sys.boot_completed 2>/dev/null | tr -d '\r')" == 1 ]]; then
    booted=1
    break
  fi
  sleep 5
done
[[ "$booted" == 1 ]] || { echo "Boot timed out"; exit 1; }
actual_api="$("$adb" shell getprop ro.build.version.sdk | tr -d '\r')"
actual_abi="$("$adb" shell getprop ro.product.cpu.abi | tr -d '\r')"
"$adb" push "$work/aaudio_smoke" /data/local/tmp/aaudio_smoke
"$adb" shell chmod 755 /data/local/tmp/aaudio_smoke
page_size="$("$adb" shell /data/local/tmp/aaudio_smoke --page-size | tr -d '\r')"
echo "Booted API=$actual_api ABI=$actual_abi page_size=$page_size"
[[ "$actual_api" == "$API" && "$actual_abi" == "$ABI" ]]
if [[ "$API" == 36 ]]; then [[ "$page_size" == 16384 ]]; fi

"$adb" push "$work/build/native_audio_tests" /data/local/tmp/native_audio_tests
"$adb" shell chmod 755 /data/local/tmp/native_audio_tests
"$adb" shell /data/local/tmp/native_audio_tests
echo "Offline mixer passed."
{
  echo "### Android API $actual_api / $actual_abi"
  echo "- Page size: $page_size bytes"
  echo "- Offline mixer: passed"
} >> "$GITHUB_STEP_SUMMARY"

parec --device=ci_audio.monitor --format=s16le --rate=48000 --channels=2 \
  > "$work/capture.raw" 2> "$work/capture.log" &
capture_pid=$!
sleep 1
if timeout 30 "$adb" shell /data/local/tmp/aaudio_smoke; then
  echo "- AAudio shell smoke test: passed" >> "$GITHUB_STEP_SUMMARY"
else
  echo "::warning::AAudio shell smoke test failed; see log. Emulator audio availability and shell context can affect this result."
  echo "- AAudio shell smoke test: failed (see log)" >> "$GITHUB_STEP_SUMMARY"
fi
sleep 1
kill "$capture_pid" 2>/dev/null || true
wait "$capture_pid" 2>/dev/null || true
capture_pid=""
python3 - "$work/capture.raw" <<'PY'
import array, pathlib, sys
data = pathlib.Path(sys.argv[1]).read_bytes()
samples = array.array("h")
samples.frombytes(data[:len(data) // 2 * 2])
peak = max((abs(s) for s in samples), default=0)
print(f"Virtual sink capture: samples={len(samples)} peak={peak}")
with open(__import__("os").environ["GITHUB_STEP_SUMMARY"], "a") as f:
    f.write(f"- Virtual sink capture: {'signal detected' if peak > 20 else 'no signal detected'} (peak {peak})\n")
PY
