# FM1 Buddy — Freenove platform integration

This branch preserves the original project and adds a documented downstream
integration. Upstream README content remains below its entry-point link.
The guide does not change source/dependency license boundaries.

- Original source: https://github.com/konsumer/fm1buddy
- Retained base: 65b8760d1365e84e5bd799c7fa1d3e0d7c3b4fe2
- Reviewed development head: 6fc9e30104130fa154dce4564b362d776c46257b
- Qualified code checkpoint: c20b4b586e4427120849b0a374c2d2ea14c90fd1
- Root source license: GPL-3.0-only; dependencies/assets remain separate.

## Downstream changes and date

Modified by ESP32 Platform contributors during 2026-11-22 through 2026-12-05;
this integration/publication note was prepared 2026-12-05. Original authorship,
source history and required notices are retained.

Reuses upstream FNK0104S support and preserves matched v0.1.44. Adds an APP_TEST-aware screen self-update guard and a managed Settings/UART return which refuses during active jobs/recording/disk work. Pedal updating is separate; no substitute FM1 implementation was introduced.

## Build and source

Build the matched-release `cyd-s3-4` environment with `FM1BUDDY_LAUNCHER_RETURN=1` and the correctly quoted `FM1BUDDY_VERSION` string `v0.1.44-launcher.2`. Read [integration/build evidence](LAUNCHER_INTEGRATION.md) and [actual license inventory](LICENSING.md). Do not silently move to the refactored upstream main.

The maintained workstation builds are recorded; a fresh external developer
machine has not been qualified. A documentation/notice-only publication commit
is not a new firmware build or physical result.

## Integration and data ownership

Keep GPL-3.0-only source and complete notices. Retain the source-built MIT loader under loader/ and its generated source header; it is not Outrigger’s external JieLi blob. Settings remain the original matched application’s data. A rebuild is not the exact original installation backup.

On managed firmware install only a measured/checksummed ESP32-S3 raw app through
Launcher after verified current flash/SD backups and live ownership checks.
Never substitute a generated factory image, bootloader or partition table.
Use dynamic allocation rather than reserving all remaining flash for an app.

## Qualification

Installed launcher.2; owner reports basic pedal operation.

Source inspection, host tests, successful compilation, ROM image verification
and actual hardware/owner use are distinct. Detailed pedal/update/store, second
Mac, outage/hold/profile and full-image restoration checks must not be inferred
from another result. Public binary/license clearance is separate from source
publication. No private backups, runtime pairing state or test ZIPs are included
as approved public artifacts.
