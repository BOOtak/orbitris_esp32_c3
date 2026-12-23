#pragma once

#include <array>

#include "stats.h"
#include "data/highscore.h"
#include "game_lib/screen.h"
#include "game_lib/button_grid_manager.h"

namespace {
constexpr auto KEYS_COUNT = 40;
}

class HighscoreInputScreen : public Screen {
public:
  HighscoreInputScreen(const Stats& stats, HighscoreTable& highscores);

  virtual void init() override;

  virtual Screen* update() override;

  virtual void draw() const override;

private:
  const Stats& stats_;
  HighscoreTable& highscores_;
  Button keyboard_[KEYS_COUNT];
  ButtonGridManager manager_;
  std::array<char, HIGHSCORE_NAME_SIZE> name_;
  int cursor_position_;
};
