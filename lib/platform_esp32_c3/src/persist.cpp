#include "platform/persist.h"

#include <Preferences.h>

#include "platform/trace.h"

constexpr auto PREFERENCES_GAME = "game";

static Preferences preferences;

bool load_blob(const char *key_name, char *out, size_t size) {
  if (!preferences.begin(PREFERENCES_GAME, true)) {
    trace("Unable to read preferences!\n");
    return false;
  }

  auto read_bytes = preferences.getBytes(key_name, out, size);
  if (read_bytes != size) {
    trace("%s read mismatch: Size %zu, got %zu!\n", key_name, size, read_bytes);
    preferences.end();
    return false;
  }

  preferences.end();
  return true;
}

bool persist_blob(const char *key_name, const char *blob, size_t size) {
  if (!preferences.begin(PREFERENCES_GAME, false)) {
    trace("Unable to open preferences for writing!\n");
    return false;
  } else {
    trace("Prefs open for writing OK!\n");
  }

  auto written_bytes = preferences.putBytes(key_name, blob, size);
  if (written_bytes != size) {
    trace("%s write size mismatch: Size %zu, written %zu\n", key_name, size, written_bytes);
    preferences.end();
    return false;
  }

  preferences.end();
  return true;
}
