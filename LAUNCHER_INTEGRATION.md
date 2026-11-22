# Freenove Launcher integration candidate

Based on upstream **v0.1.44**, commit
`65b8760d1365e84e5bd799c7fa1d3e0d7c3b4fe2`. This is the version string found in
the owner's validated flash prefix; full image/release matching is still pending.
GPL-3.0-only, original history/notices retained. No device has been flashed.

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

## Qualification still required

- Build `cyd-s3-4` against the pinned release configuration; record image/hash.
- Preserve full existing flash and SD, identify PCB revision and actual app size.
- Under approved Launcher installation, confirm the self-update message returns
  before any OTA write, and all other app images/metadata retain their hashes.
- Recheck normal standalone self-update in a separately approved test if needed.
- Validate original features, settings, MIDI, SD, warm boot and return to Launcher.

This patch does not add a return button or change reboot/power behavior. Existing
Launcher power-on/deep-sleep entry and ROM recovery need physical validation.
Tracking and approval gates: https://gitea.katrax.xyz/katrax/esp32-platform
