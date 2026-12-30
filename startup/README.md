# Time to the first lux reading

The previous ARM64 build was version 0.1.0 (1) from
[bf23d212](https://github.com/Ashtray-Archer/ambient-light/commit/bf23d212d695f4fd62d7280d5301748de9fbfcf8).
Its [artifact](https://github.com/Ashtray-Archer/ambient-light/actions/runs/42005280862/artifacts/13403739046)
contains an ARM64 APK with SHA-256
`1712e601c05a24307f598349c6e8516549007347beda4dac75a1be7e1729a054`.
An APK on disk cannot identify the installed revision.

## What delayed activation

The earlier [API 35 emulator log](https://github.com/Ashtray-Archer/ambient-light/actions/runs/42005280862/artifacts/13404358399)
shows a window initialization at 09:51:16.196, focus notification on the UI
thread at 16.226 and the first post at 16.606. The native loop spent 409 ms
on that frame. Its focus handler could only start registration after that
draw returned. This ordering cost roughly 380 ms after the focus notification
in that run. How long the light event took afterwards is unknown.

The revised loop registers on resume. An event arriving before the surface
is ready survives window creation. Waiting indefinitely for a queued event
is reasonable when nothing is changing. Changing that wait to periodic
polling would not make the sensor deliver its first event sooner.

## What the renderer spent time on

[Raw measurements in nanoseconds](draws.tsv) come from 11 alternating pairs
of fresh Linux x86-64 processes, pinned to one CPU. Both builds called the
actual shared draw function with a 720 × 1600 memory surface, stride 736.
Each process drew WAITING, then 0 lux, then 128.56 lux without clearing
the cache between draws. The window and log implementations were test
doubles. Wall times include window calls and exclude reference comparisons.
ICK c61e4482 compiled both at C17 -O2. Both used Subpixel 83ea1bf4, charcoal
38d68997 and the same display text.

| Draw | Previous median ms | Revised median ms | Runtime calls to the coverage renderer |
| --- | ---: | ---: | ---: |
| WAITING | 1221.868 | 12.585 | 17 → 0 |
| First reading of 0 lux | 1279.274 | 3.273 | 9 → 0 |
| Change to 128.56 lux | 1805.670 | 3.273 | 6 → 0 |

The median of the first two draws summed within each process fell from
2501.142 ms to 17.139 ms. All 66 frames matched the reference pixels,
including row padding. Measured inside the original coverage routine, the
median share of those two draws was 99.2%. Generating the masks at build
time removes that work from this path. The stripped ARM64 library grew
from 75,392 to 228,152 bytes. The shipped APK size also depends on compression.

These are host rendering times. A real launch can skip the waiting frame.
The C67 test must measure sensor activation, event handling and posting
on the same run. No physical latency is inferred here.
