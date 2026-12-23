#include "persist.h"
#include "platform/persist.h"

constexpr auto PREFERENCES_GAME = "game";
constexpr auto KEY_STATS = "stats";
constexpr auto KEY_HIGHSCORES = "highscores";

bool load_highscores(HighscoreTable &out) {
  return load_blob(KEY_HIGHSCORES, out);
}

bool persist_highscores(const HighscoreTable &highscores) {
  return persist_blob(KEY_HIGHSCORES, highscores);
}

bool load_stats(Stats &out) {
  return load_blob(KEY_STATS, out);
}

bool persist_stats(const Stats &stats) {
  return persist_blob(KEY_STATS, stats);
}
