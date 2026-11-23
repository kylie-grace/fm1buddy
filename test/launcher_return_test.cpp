// Host checks compile the actual guarded HAL functions, not a policy translation.
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <cstdio>

struct esp_partition_t { uint32_t address = 0x10000, size = 0x180000; } partition;
#pragma pack(push, 1)
struct esp_image_header_t {
  uint8_t magic = 0xE9, segment_count = 1, unused[10] = {};
  uint16_t chip_id = 9;
  uint8_t tail[10] = {};
} image;
#pragma pack(pop)
static_assert(sizeof image == 24, "ESP app header test subset");
constexpr int ESP_PARTITION_TYPE_APP = 0, ESP_PARTITION_SUBTYPE_APP_TEST = 0x20;
constexpr int ESP_OK = 0, ESP_IMAGE_HEADER_MAGIC = 0xE9, ESP_CHIP_ID_ESP32S3 = 9;
constexpr int ESP_IMAGE_MAX_SEGMENTS = 16, ESP_SLEEP_WAKEUP_TIMER = 4;
bool present = true, readable = true, timerOkay = true, recording = false, playing = false;
bool disk = false, recovery = false, acknowledgeTouch = true;
uint32_t ticks = 0;
unsigned timers = 0, disabledTimers = 0, sleeps = 0, pausedMidi = 0, reads = 0;
std::atomic<bool> touchStop{false}, touchStopped{false};
int touchMux;
#define portENTER_CRITICAL(x) ((void)(x))
#define portEXIT_CRITICAL(x) ((void)(x))
const esp_partition_t* esp_partition_find_first(int type, int subtype, const char*) {
  assert(type == 0 && subtype == 0x20); return present ? &partition : nullptr;
}
int esp_partition_read(const esp_partition_t*, unsigned at, void* out, size_t size) {
  assert(at == 0 && size == sizeof image); ++reads;
  memcpy(out, &image, size); return readable ? ESP_OK : -1;
}
int esp_sleep_enable_timer_wakeup(uint64_t us) { assert(us == 100000); ++timers; return timerOkay ? 0 : -1; }
int esp_sleep_disable_wakeup_source(int source) { assert(source == ESP_SLEEP_WAKEUP_TIMER); ++disabledTimers; return 0; }
void delay(uint32_t ms) { ticks += ms; if (acknowledgeTouch && touchStop) touchStopped = true; }
namespace jobs { std::atomic<bool> running{false}; }
namespace record { bool recording() { return ::recording; } }
namespace play { bool playing() { return ::playing; } }
namespace midi { void route(bool on) { assert(!on); ++pausedMidi; } }
struct Sleeping {};
namespace hal {
uint32_t millis() { return ticks; }
bool diskMode() { return disk; }
bool recoveryMode() { return recovery; }
void sleep() { ++sleeps; throw Sleeping{}; }
bool launcherAvailable();
const char* returnToLauncher();
}
#include "launcher_return_functions.h"

static void reset() {
  present = readable = timerOkay = acknowledgeTouch = true;
  recording = playing = disk = recovery = false;
  jobs::running = touchStop = touchStopped = false;
  partition = esp_partition_t{}; image = esp_image_header_t{};
  timers = disabledTimers = sleeps = pausedMidi = reads = ticks = 0;
}
int main() {
#if FM1BUDDY_LAUNCHER_RETURN && defined(ST7796_DRIVER)
  reset(); assert(hal::launcherAvailable());
  present = false; assert(!hal::launcherAvailable()); present = true;
  readable = false; assert(!hal::launcherAvailable()); readable = true;
  partition.address = 0x20000; assert(!hal::launcherAvailable()); partition.address = 0x10000;
  partition.size = 23; assert(!hal::launcherAvailable()); partition.size = 0x180000;
  image.magic = 0; assert(!hal::launcherAvailable()); image.magic = 0xE9;
  image.chip_id = 0; assert(!hal::launcherAvailable()); image.chip_id = 9;
  image.segment_count = 0; assert(!hal::launcherAvailable());
  image.segment_count = 17; assert(!hal::launcherAvailable()); image.segment_count = 1;
  for (unsigned condition = 0; condition < 5; ++condition) {
    reset();
    if (condition == 0) jobs::running = true;
    if (condition == 1) recording = true;
    if (condition == 2) playing = true;
    if (condition == 3) disk = true;
    if (condition == 4) recovery = true;
    assert(hal::returnToLauncher()); assert(timers == 0 && sleeps == 0 && pausedMidi == 0);
  }
  reset(); timerOkay = false;
  assert(hal::returnToLauncher()); assert(!touchStop && !sleeps && !pausedMidi);
  reset(); acknowledgeTouch = false;
  assert(hal::returnToLauncher()); assert(!touchStop && disabledTimers == 1 && !sleeps && !pausedMidi);
  reset();
  try { hal::returnToLauncher(); assert(false); } catch (const Sleeping&) {}
  assert(timers == 1 && sleeps == 1 && pausedMidi == 1 && touchStopped);
  puts("PASS actual managed HAL header, busy gates, touch-timeout cancellation and timer/sleep path");
#else
  reset(); assert(!hal::launcherAvailable()); assert(hal::returnToLauncher());
  assert(reads == 0 && timers == 0 && sleeps == 0 && pausedMidi == 0);
  puts("PASS unmanaged HAL remains unavailable without hardware/storage side effects");
#endif
}
