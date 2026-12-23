#include "transition.h"

#include "draw.h"
#include "draw_mask.h"
#include "game_utils.h"

static void draw_tarnsition_zoom_out();

static void draw_tarnsition_zoom_in();

static void draw_transition_dissolve();

static void draw_transition_none();

Screen* transition_from_screen = nullptr;
Screen* transition_to_screen = nullptr;

static float transition_progress = 0.0f;
static TransitionParams transition_params;

void (*draw_transition)();

void start_transition(Screen* from, Screen* to, TransitionParams params) {
  transition_from_screen = from;
  transition_to_screen = to;
  transition_progress = 0.0f;
  transition_params = params;

  // Init new state when transition begins
  transition_to_screen->init();

  switch (params.kind) {
    case TransitionKind::ZOOM_IN:
      draw_transition = draw_tarnsition_zoom_in;
      break;
    case TransitionKind::ZOOM_OUT:
      draw_transition = draw_tarnsition_zoom_out;
      break;
    case TransitionKind::DISSOLVE:
      draw_transition = draw_transition_dissolve;
      break;
    case TransitionKind::NONE:
    default:
      draw_transition = draw_transition_none;
      break;
  }
}

bool update_transition() {
  transition_progress += transition_params.speed;

  transition_to_screen->update();

  if (transition_progress >= 1.0f) {
    // Called only when transition ends
    transition_from_screen->close();
    transition_from_screen = transition_to_screen;
    transition_to_screen = nullptr;
    return true;
  }

  return false;
}

static void draw_transition_none() {
  transition_to_screen->draw();
}

static void draw_transition_dissolve() {
  float ease_progress = ease_out_cubic(transition_progress);
  int mask_index = (int)remap(ease_progress, 0.0f, 1.0f, 0.0f, get_masks_count() - 1);
  DrawMask new_mask = get_mask(mask_index);
  DrawMask old_mask = ~new_mask;
  begin_mask(old_mask);
  transition_from_screen->draw();
  end_mask();
  end_screen_scale();
  begin_mask(new_mask);
  transition_to_screen->draw();
  end_mask();
}

static void draw_tarnsition_zoom_in() {
  constexpr float zoom_end_old = 3.0f;
  constexpr float zoom_start_new = 0.2f;

  float ease_progress = ease_out_cubic(transition_progress);
  float zoom_old = my_lerp(1.0f, zoom_end_old, ease_progress);
  float zoom_new = my_lerp(zoom_start_new, 1.0f, ease_progress);

  int mask_index = (int)remap(ease_progress, 0.0f, 1.0f, 0.0f, get_masks_count() - 1);
  DrawMask new_mask = get_mask(mask_index);
  DrawMask old_mask = ~new_mask;

  begin_screen_scale(zoom_old);
  begin_mask(old_mask);
  transition_from_screen->draw();
  end_mask();
  end_screen_scale();
  begin_screen_scale(zoom_new);
  begin_mask(new_mask);
  transition_to_screen->draw();
  end_mask();
  end_screen_scale();
}

static void draw_tarnsition_zoom_out() {
  constexpr float zoom_end_old = 0.2f;
  constexpr float zoom_start_new = 3.0f;

  float ease_progress = ease_out_cubic(transition_progress);
  float zoom_old = my_lerp(1.0f, zoom_end_old, ease_progress);
  float zoom_new = my_lerp(zoom_start_new, 1.0f, ease_progress);

  int mask_index = (int)remap(ease_progress, 0.0f, 1.0f, 0.0f, get_masks_count() - 1);
  DrawMask new_mask = get_mask(mask_index);
  DrawMask old_mask = ~new_mask;

  begin_screen_scale(zoom_old);
  begin_mask(old_mask);
  transition_from_screen->draw();
  end_mask();
  end_screen_scale();
  begin_screen_scale(zoom_new);
  begin_mask(new_mask);
  transition_to_screen->draw();
  end_mask();
  end_screen_scale();
}
