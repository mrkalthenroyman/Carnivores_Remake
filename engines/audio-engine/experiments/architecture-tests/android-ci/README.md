# Android cloud validation

This experiment builds the architecture-test audio core with NDK r27c and runs
its offline mixer test on temporary Android emulators in GitHub Actions.
The matrix covers API 26 x86, API 30 x86_64, and API 36 x86_64 with 16 KB pages.
Jobs use standard Ubuntu hosted runners and do not retain device images.

The AAudio smoke test is a separate native shell process. It reports whether
an output stream delivered callbacks. An unavailable audio service or shell
restriction can make this check fail even when offline tests pass. The job
summary records the result separately. A PulseAudio null sink captures the
emulator's output to check for a signal, without a physical speaker.
This does not validate an Android
backend in the audio core or measure physical audio latency.

ARM Android runtime execution, app lifecycle, and physical audio output
require further testing on suitable devices. The CMake core remains a C++17
prototype; the planned C23 engine is a separate implementation.
