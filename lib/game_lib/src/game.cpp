#include "game.h"

#include "screen.h"
#include "table_math.h"

#include "platform/entrypoint.h"

static Game* game;

void init_game() {
  game = create_game();
  game->init();
}

void update_game() {
  game->update_draw_frame();
}

const char* game_name() {
  return game->name();
}

constexpr TransitionParams default_params = { TransitionKind::ZOOM_IN, 1.0f / 25 };

void Game::init() {
  init_trig_tables();
  current_screen_ = init_screen();
  transition_rules_ = get_transition_rules(transition_rules_count_);
  current_screen_->init();
  in_transition_ = false;
}

void Game::update_draw_frame() {
  if (in_transition_) {
    in_transition_ = !update_transition();
    if (!in_transition_) {
      current_screen_ = new_screen_;
    }
  } else {
    update_screen();
  }

  if (in_transition_) {
    draw_transition();
  } else {
    current_screen_->draw();
  }
}

const char* Game::name() const {
  return "Game";
}

TransitionParams Game::find_transition_params() const {
  if (!transition_rules_) {
    return default_params;
  }

  // Linear complexity, whatever
  for (size_t i = 0; i < transition_rules_count_; i++) {
    if (transition_rules_[i].from == current_screen_ && transition_rules_[i].to == new_screen_) {
      return transition_rules_[i].params;
    }
  }

  return default_params;
}

void Game::update_screen() {
  new_screen_ = current_screen_->update();
  if (new_screen_ != current_screen_) {
    in_transition_ = true;
    start_transition(current_screen_, new_screen_, find_transition_params());
  }
}
