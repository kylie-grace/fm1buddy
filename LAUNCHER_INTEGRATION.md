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

This patch does not add a return button or change reboot/power behavior. Existing
Launcher deep-sleep return passed once; power-on/failure recovery and full-image
restoration remain to be physically qualified.
Tracking and approval gates: https://gitea.katrax.xyz/katrax/esp32-platform
