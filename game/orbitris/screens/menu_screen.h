#pragma once

#include "stats.h"
#include "game_lib/button.h"
#include "game_lib/button_grid_manager.h"
#include "game_lib/screen.h"

constexpr int BUTTONS_COUNT = 3;

class MenuScreen : public Screen {
public:
  MenuScreen(Stats& stats);

  virtual void init() override;

  virtual Screen* update() override;

  virtual void draw() const override;

private:
  Stats& stats_;
  Button menu_buttons_[BUTTONS_COUNT];
  int grid_map_[BUTTONS_COUNT];
  ButtonGridManager manager_;
};
