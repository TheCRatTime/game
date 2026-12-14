/*
 * Copyright (C) 2026 TheCRatTime
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "game.h"
#include "objects.h"
#include "screen.h"

#include <stdio.h>
#include <string.h>

char map[MAP_HE][MAP_WI] = {0};
static char screen[MAP_HE][MAP_WI+1] = {0};

static short calc_p_power(void) {
  return game.player.atk + pow_i(game.player.right_hand);
}

int map_can(int x, int y) {
  if (x < 0 || y < 0 || y > MAP_HE-1 || x > MAP_WI-1)
    return 0;
  return 1;
}

int map_step(int x, int y) {
  if (!map_can(x, y) || map[y][x] != MAP_FLOOR)
    return 0;
  return 1;
}

void draw(void) {
  int y, x;
  entity* e;
  item* i;
  
  memset(screen, 0, sizeof(screen));

  /* Just map */
  for (y = 0; y < MAP_HE; y++) {
    for (x = 0; x < MAP_WI; x++) {
      screen[y][x] = map[y][x];
    }
    screen[y][x] = '\n';
  }

  /* Items */
  for (i = game.items; i != NULL; i = i->next) {
    if (map_can(i->x, i->y)) {
      screen[i->y][i->x] = icon_i(i);
    }
  }

  /* Entities */
  for (e = game.entities; e != NULL; e = e->next) {
    if (map_can(e->x, e->y)) {
      screen[e->y][e->x] = icon_e(e);
    }
  }

  /* Player */
  if (map_can(game.player.x, game.player.y)) {
    screen[game.player.y][game.player.x] = icon_p();
  }

  fwrite(screen, 1, sizeof(screen), stdout);

  /* Info. */
  printf("YOU: HP:%hd/%hd, ATK:%hd, TURN:%lu\n",
         game.player.hp, game.player.max_hp,
         calc_p_power(), game.turn);
  fflush(stdout);
}

void msg(const char* s) {
  puts(s);
}

/* Disable -Wformat-nonliteral */
/* This need for next vprintf(fmt, ap); ...; */
#ifdef __clang__
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wformat-nonliteral"
#endif /* __clang__ */

void vmsgf(const char* fmt, va_list ap) {
  vprintf(fmt, ap);
  putchar('\n');
}

#ifdef __clang__
# pragma clang diagnostic pop
#endif /* __clang__ */

void msgf(const char* fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  vmsgf(fmt, ap);
  va_end(ap);
}

void nmsg(const char* s) {
  fputs(s, stdout);
}

/* Disable again. */
#ifdef __clang__
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wformat-nonliteral"
#endif /* __clang__ */

void vnmsgf(const char* fmt, va_list ap) {
  vprintf(fmt, ap);
}

#ifdef __clang__
# pragma clang diagnostic pop
#endif /* __clang__ */

void nmsgf(const char* fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  vnmsgf(fmt, ap);
  va_end(ap);
}
