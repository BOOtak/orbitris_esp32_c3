#pragma once

#include "data/highscore.h"
#include "game_lib/game.h"
#include "game_lib/screen.h"
#include "stats.h"

struct OrbitrisGame : public Game {
  Screen* init_screen() override;

  TransitionRule* get_transition_rules(size_t& count) const override;

  const char* name() const override;

private:
  Stats stats_{};
  HighscoreTable highscores_{};
};
