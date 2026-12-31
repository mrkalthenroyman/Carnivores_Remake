# Audio architecture validation experiment

This is a bounded C++17 audio prototype experiment. It does not establish the canonical Audio Engine implementation or complete the project's platform acceptance criteria.

The Windows jobs build x86, x64 and ARM64, verify the executable machine type and run the offline mixer tests. The ARM64 job also attempts the WASAPI device test. A missing audio endpoint can cause that step to fail; its outcome and backend diagnostics remain visible in the job log. The device step is allowed to fail so offline results remain available.

The Linux ARMv7 job runs the offline mixer through QEMU user mode. It does not test WASAPI.

The source is the previously tested prototype. The Windows device test uses silent PCM and checks frame progress, backend state and dropped commands. It does not measure audible quality or latency.
