#include "game_lib/screen.h"

#include "game_lib/button_grid_manager.h"
#include "game_lib/types.h"

constexpr auto PAUSE_BUTTONS_COUNT = 2;

class PauseScreen : public Screen {
public:
  PauseScreen();

  virtual void init() override;

  virtual Screen* update() override;

  virtual void draw() const override;

private:
  Vector2 text_size_;
  char text_buffer_[100];
  Button pause_buttons_[PAUSE_BUTTONS_COUNT];
  int grid_map_[PAUSE_BUTTONS_COUNT];
  ButtonGridManager manager_;
  mutable bool first_draw_;
};
