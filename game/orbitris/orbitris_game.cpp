#include "orbitris_game.h"

#include "persist.h"

#include "screens.h"
#include "screens/highscore/default_scores.h"
#include "screens/game/game_screen.h"
#include "screens/game_over_screen.h"
#include "screens/menu_screen.h"
#include "screens/pause_screen.h"
#include "screens/highscore_input_screen.h"
#include "screens/highscore/highscore_screen.h"
#include "screens/authors/authors_screen.h"
#include "transitions.h"

Screen* OrbitrisGame::init_screen() {
  if (!load_highscores(highscores_)) {
    highscores_ = init_highscores;
  }

  if (!load_stats(stats_) || !stats_.in_game) {
    stats_ = {};
  }

  screens::game_screen = new GameScreen(stats_);
  screens::game_over_screen = new GameOverScreen(stats_, highscores_);
  screens::menu_screen = new MenuScreen(stats_);
  screens::pause_screen = new PauseScreen();
  screens::highscore_input_screen = new HighscoreInputScreen(stats_, highscores_);
  screens::highscore_screen = new HighscoreTableScreen(highscores_);
  screens::authors_screen = new AuthorsScreen();

  if (stats_.in_game) {
    return screens::game_screen;
  } else {
    return screens::menu_screen;
  }
}

TransitionRule* OrbitrisGame::get_transition_rules(size_t& count) const {
  return transitions::get_transition_rules(count);
}

const char* OrbitrisGame::name() const {
  return "Orbitris ESP32 C3 port";
}

Game* create_game() {
  return new OrbitrisGame();
}
