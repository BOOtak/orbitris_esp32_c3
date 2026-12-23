#include "transitions.h"

#include <array>

#include "screens.h"

static TransitionRule rules[]{
  { screens::menu_screen, screens::authors_screen, { TransitionKind::NONE, 1.0f } },
  { screens::pause_screen, screens::game_screen, { TransitionKind::NONE, 1.0f } },
  { screens::game_screen, screens::pause_screen, { TransitionKind::NONE, 1.0f } },
  { screens::pause_screen, screens::menu_screen, { TransitionKind::ZOOM_OUT, 1.0f / 25 } },
  { screens::highscore_screen, screens::menu_screen, { TransitionKind::ZOOM_OUT, 1.0f / 25 } },
  { screens::authors_screen, screens::menu_screen, { TransitionKind::ZOOM_OUT, 1.0f / 25 } },
  { screens::game_screen, screens::game_over_screen, { TransitionKind::ZOOM_OUT, 1.0f / 60 } },
  { screens::game_over_screen, screens::game_screen, { TransitionKind::ZOOM_IN, 1.0f / 25 } }
};

namespace transitions {
TransitionRule* get_transition_rules(size_t& count) {
  count = std::size(rules);
  return rules;
}
}
