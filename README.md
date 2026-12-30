# Ambient Light

A small DEX-free NativeActivity instrument displaying Android's actual light
reading in lux. Missing light hardware and failed activation are explicit
states; no accelerometer/proximity reading is substituted. The source was
absent before this SUN, so this establishes its first implementation rather
than claiming an existing app was upgraded.

The narrow Android adapter and packaging are shared with Gyroscope and
Magnetometer in the pinned utilities repository. Continuous 5×7 geometry and
8×8 coverage come only from `rough.framebuffer`. This repository owns its
manifest, label, package identity, dependency pins, build workflow and APK
acceptance. No renderer copy is embedded here.

Package: `com.isomorphisms.ambientlight`, version 0.1.1, versionCode 2.
Persistent public development certificate SHA-256:
`DE:9B:1D:47:C5:A6:5E:6D:46:A2:04:B7:9D:D9:EE:56:6B:9D:3C:98:32:BA:81:EB:C4:21:3D:33:92:E9:2F:F9`.

CI checks out pinned shared sources, qualifies ICK stages and builds ARMv7,
ARM64 and x86-64 APKs. ICK produces maintained C; NDK assembles/links and
provides upstream NativeActivity glue. The existing hosted signer performs
APK signing. No phone-side build is required.

APK inspection, same-candidate replacement, launch, posted frame, emulator
memory and APK sizes are separate configured checks until their run passes.
Physical MIRO A1/C67 readings, responsiveness, light response and typography
remain unverified. No calibration or photometric accuracy is claimed.

## First reading

The meter begins listening on resume. A reading received before the window
opens survives focus gain. WAITING means Android has yet to report a value.
Zero lux means Android reported zero. Turning the screen off and returning to
the same light can produce the same initial timestamp on a new subscription.

Tap anywhere to show the latest startup timings in milliseconds. Tap again
to hide them. Screenshot the first run before leaving the app. On returning,
check a second run in the same light, then cover and uncover the sensor.
Compare the two RUN numbers. A dash means a milestone has no time yet.

| Row | Interval |
| --- | --- |
| PROCESS AGE | Kernel process creation to native entry, approximate. A prestarted or reused process can be older than this launch. |
| SENSOR SETUP | Native entry through sensor and queue discovery |
| RESUME TO CALL | Resume through the start of registration |
| REGISTER | Time spent registering with Android |
| WAIT FOR LUX | Registration return to handling the first valid light event |
| LUX TO POST | That event to the first successful post with a measurement |
| GLYPHS | Time inside glyph lookups across startup frames, included in the intervals above |
| RESUME TO POST | Total from resume through the first reading post |

A post hands the frame to Android. Actual display time and the time from
a launcher tap are outside these measurements. The app logs native entry
to the first reading post as well. Quiet sensors do not trigger timed polls.
A transient failure posting the first reading gets up to three retries.
Equal values with newer timestamps keep their place in the event sequence
without repainting a measurement already on screen.

After the generic launch check the emulator job requires a separate
`first_lux` record for that process and captures another screenshot. A
waiting frame alone cannot pass the measurement check.

[The shared adapter](https://github.com/Ashtray-Archer/utilities-android-phone-user/tree/118ae99872250319bb865ec74f437c10180167bf/instrument)
builds its masks with the same pinned Subpixel renderer and checks them
against fresh coverage. [The host comparison](startup/README.md) isolates
rendering from sensor delivery. Physical latency on the C67 remains open.
