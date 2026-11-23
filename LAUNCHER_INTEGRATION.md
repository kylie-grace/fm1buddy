# Freenove Launcher integration candidate

Based on upstream **v0.1.44**, commit
`65b8760d1365e84e5bd799c7fa1d3e0d7c3b4fe2`. This is the version string found in
the owner's original firmware. Both complete 16 MB flash backups match, and the
entire 2,165,888-byte original application, bootloader and table match the official
release. Exact originals and relevant SD files are preserved on F:. GPL-3.0-only,
original history/notices retained. The guarded candidate is now installed through
Launcher after explicit owner approval.

The existing `cyd-s3-4` environment already supports FNK0104S. Display, touch,
SD, USB/MIDI and application code remain upstream's implementations.

## Self-update safety change

Before reading an update file or selecting/erasing an OTA destination,
`hal::selfUpdate()` checks for an app/test partition. Launcher reserves such a
partition and owns the remaining app slots. Updating blindly to the next OTA
slot could overwrite another application. Under that layout, FM1 Buddy now says:
"Update FM1 Buddy through Launcher on this device."

The standalone default16 MB layout has no app/test partition; its existing
self-update remains available. This conservative check also blocks self-update
with another test-partition firmware manager. No Launcher NVS key is written,
no setting is changed, and no flash-write API is invoked by the guard itself.
FM-1/SMK firmware updates are unrelated and remain unchanged.

This is a deliberate compatibility change, not a replacement for a verified
backup. Original installed firmware must be preserved independently. Rebuilding
this candidate must never be presented as recovering the exact original binary.

## Build and physical qualification

The host build at source `f4299356e09afc8b34fd80558e48ff970fd6b886` passed:
`cyd-s3-4`, visible version `v0.1.44-launcher.1`, application 2,166,256 bytes,
SHA-256 `ab7c147fb745275d3ae6e081b2c575a5fe1de96e190503563b730a24e408ebe3`.
Offline image checksum/hash is valid and the update guard is present. Build
procedure and sanitized manifest live in the coordinating repository's
`docs/BUILD.md` and `docs/evidence/20261122-175758-fm1buddyrelease-08e1cc28.json`.
Physical results on the owner FNK0104S: installed from Launcher's SD browser into
fm1bud/ota_0 at 0x1A0000/0x220000; actual table MD5 and both application ROM digests
pass. Full candidate byte readback matches exactly. All six original FM1 settings
records remain unchanged, with zero page/entry/blob-data CRC errors. Owner confirms
FM1 display/boot. Existing sleep command plus real touch woke a working Launcher;
its installed-app menu relaunched FM1 and native console/SD listing responded.

Remaining: real FM1 connectivity/USB/MIDI manual regression (same USB port as PC),
physical guard-message/standalone updater checks if separately approved, and failed-
app/full-restore qualification in the coordinating project. Normal source behavior
is preserved; no pedal firmware update has been performed. No automatic rollback
or full hardware qualification is claimed.

## Managed return control: v0.1.44-launcher.2

The matched release now adds a **Return to Launcher** row at the top of Settings
when built with `FM1BUDDY_LAUNCHER_RETURN=1` for the FNK0104S/ST7796. It is shown
only when a readable APP_TEST image exists at `0x10000`, with ESP image magic,
ESP32-S3 chip ID and a valid segment count. Standalone builds, other board
profiles and the simulator keep their existing behavior and do not show the row.
The previous self-updater guard remains unchanged.

The common HAL operation also backs the managed UART `launcher` command. It
refuses while a job is running (including firmware/loader/backup/update work), a
WAV is recording or finishing, playback is active, or USB disk/recovery mode is
in use. An idle connected pedal or computer does not block return. Runtime MIDI
routing pauses without saving its setting; existing tracked-note cleanup gets a
short USB drain opportunity. No new NVS save is introduced.

The return operation requests a 100 ms timer wake and reuses the release's
existing deep-sleep display/GPIO/log cleanup. The touch task must acknowledge
stopping between readings first. A bounded failure cancels that request under
the existing touch mutex and disables the new timer, keeping the error visible
without entering an I2C operation behind a suspended task. Launcher must retain
the qualified `DDLB=false` configuration; it releases the held backlight and
touch-reset pads when it starts. Power-on/failure recovery and full-image
restoration remain separate qualification work.

Host checks compile the actual two HAL function bodies, with source/function
SHA-256 evidence, against SDK/I/O stand-ins. Managed cases cover header checks,
each busy condition, timer failure, touch timeout cancellation and the successful
timer/sleep path; standalone and other-board builds prove the feature unavailable
without hardware calls. Run `tools/test-launcher-return.ps1` in the established F:
environment. Evidence: `F:\ESP32Platform\audit\host-tests\20261123-002437-fm1-return`.
These host checks do not test real GPIO timing, USB MIDI delivery, display
readability or the visible Settings gesture. The separate physical common-HAL
return result is recorded below; neither it nor the successful v1 sleep/touch
test qualifies the v2 Settings-row gesture.

The coordinating `Build-Firmware.ps1 -Component FM1BuddyRelease` sets the visible
version `v0.1.44-launcher.2` and managed flag. Install only its raw application in
the existing owned FM1 slot after the usual independent verification; never
replace the platform's table, bootloader, NVS or other applications with the
standalone build bundle.

### v2 build evidence

Source `c20b4b586e4427120849b0a374c2d2ea14c90fd1` built successfully with the
unchanged matched-release `cyd-s3-4` platform/core pins and the flags above.
Audit: `F:\ESP32Platform\audit\builds\20261123-002518-fm1buddyrelease-ebd126fb`.
Raw application:
`F:\ESP32Platform\builds\20261123-002518-fm1buddyrelease-ebd126fb\firmware.bin`.

- Size: **2,167,840 bytes**, leaving 60,384 bytes in the existing `0x220000` slot.
- SHA-256: `d07360c470967e81dcd8deeb1e229673134daa4db368d42b16e4e23a22c60212`.
- Offline esptool image checksum and validation hash: valid; ESP32-S3 header valid.
- Visible `v0.1.44-launcher.2`, managed-return and existing self-update-guard text
  were checked in the image. Static RAM usage reported 130,924 bytes.

### v2 installation and physical return milestone

On 2026-11-23 the coordinating project installed the exact source `c20b4b5`
application above through Launcher's UART installer, replacing only the existing
FM1 application at `0x1A0000` in its `0x220000` allocation. Independent ROM
verification matched SHA-256
`d07360c470967e81dcd8deeb1e229673134daa4db368d42b16e4e23a22c60212`.
All four raw application images matched their intended binaries; bootloader and
partition table were unchanged and the table MD5 was valid. Six original
`fm1buddy` records and the existing `vdeck` record remained byte-for-byte
unchanged after programming, with zero page/entry/data CRC errors.

Cold boot produced the FM1 banner. Sending the guarded UART `launcher` command,
which invokes the same HAL function as the Settings row, returned to a responsive
Launcher through the timer-wake path. The first automated request was unconfirmed
because its read session closed immediately; the neutral-control-line retry kept
readback open and confirmed Launcher identity. This is a physical common-HAL
return result, not a host-test inference. The visible Settings-row touch gesture
and real FM1 pedal/USB/MIDI behavior remain owner-run tests, not yet performed.
Audit: `F:\ESP32Platform\audit\installs\20261123-010525-fm1-return-51f05038`.

The current 4 MiB Outrigger store was fully read and independently ROM-verified
at this milestone, preserving its post-runtime contents separately from the
initial loader-only image:
`F:\ESP32Platform\backups\20261123-010525-outrigger-store-ea1ed647\outr_store.bin`,
SHA-256 `71dcf3f27af9add325e1efea411159a76423aa51aa1114aba197acfb7951ebec`.
This region snapshot does not constitute a full-flash restore test.

The v2 raw application, checksum file and README were copied to
`/Firmware/FM1Buddy/v0.1.44-launcher.2` on SD and hash-verified. Existing native
Stream Deck and Outrigger library files were unchanged. Flush, locked dismount,
safe eject and responsive native Launcher serial return passed. Audit:
`F:\ESP32Platform\audit\installs\20261123-011510-fm1-v2-library-625693f9`.
The final SD backup contains 107 verified files / 12,999,376 bytes at
`F:\ESP32Platform\backups\20261123-011835-sd-73247400`, with manifest SHA-256
`f94efaf94511b763a79c14ce2af8b977cf4ac2269f0dc059d8993c8b679e215e`.
Original flash/SD backups are retained. Full-image restoration, repeated
switching, physical updater-guard checks and real pedal regression remain
separate incomplete qualification; no full hardware acceptance is claimed.

Tracking and approval gates: https://gitea.katrax.xyz/katrax/esp32-platform
