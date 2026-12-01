#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/transformations.h>

typedef struct {
  float pos_x;
  float pos_y;
  float direction;
  float speed;
  int dead;
  ALLEGRO_COLOR color;
} spaceship;

void render_spaceship(spaceship *s) {
  ALLEGRO_TRANSFORM transform;
  al_identity_transform(&transform);
  al_rotate_transform(&transform, s->direction);
  al_translate_transform(&transform, s->pos_x, s->pos_y);
  al_use_transform(&transform);
  al_draw_line(-8, 9, 0, -11, s->color, 3.0f);
  al_draw_line(0, -11, 8, 9, s->color, 3.0f);
  al_draw_line(-6, 4, -1, 4, s->color, 3.0f);
  al_draw_line(6, 4, 1, 4, s->color, 3.0f);
}
