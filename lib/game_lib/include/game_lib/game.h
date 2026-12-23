#pragma once

#include "screen.h"
#include "transition.h"

struct Game {
  void init();

  void update_draw_frame();

  virtual const char* name() const;

protected:
  virtual Screen* init_screen() = 0;

  virtual TransitionRule* get_transition_rules(size_t& count) const = 0;

private:
  void update_screen();

  TransitionParams find_transition_params() const;

  Screen* current_screen_ = nullptr;
  Screen* new_screen_ = nullptr;
  bool in_transition_ = false;
  TransitionRule* transition_rules_ = nullptr;
  size_t transition_rules_count_ = 0;
};

Game* create_game();
