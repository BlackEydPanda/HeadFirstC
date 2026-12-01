#include <allegro5/events.h>
#include <allegro5/keycodes.h>

int main() {
  ALLEGRO_EVENT_QUEUE *queue;
  queue = al_create_event_queue();
  ALLEGRO_EVENT event;
  al_wait_for_event(queue, &event);

  if (event.type == ALLEGRO_KEY_DOWN)
    switch (event.keyboard.keycode) {
    case ALLEGRO_KEY_LEFT:
      break;
    case ALLEGRO_KEY_RIGHT:
      break;
    case ALLEGRO_KEY_SPACE:
      break;
    }

  return 0;
}
