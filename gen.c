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
#include "gen.h"
#include "objects.h"
#include "screen.h"

#include <stdlib.h>

static int gen_level = 0;

static int spawn_i(int type) {
  int tries = 50;
  item* i = make_i();
  
  if (!i) return 1;

  i->type = (short)type;

  do {
    i->x = rand() % MAP_WI;
    i->y = rand() % MAP_HE;
    tries--;
  } while (!map_step(i->x, i->y) && tries >= 0);

  if (tries < 0) return 0;

  link_i(i);

  return 0;
}

static int spawn_e(int type) {
  int tries = 50;
  item* i = make_i();
  entity* e = make_e();
  
  if (!e || !i) return 1;

  i->type = rand() & 1 ? IT_CHEKUSHKA : IT_SEEDS;
  e->type = (short)type;
  e->inventory = i;

  switch (e->type) {
    case EN_GOPNIK:
      e->hp = (short)(10 * gen_level);
      e->atk = (short)(2 * gen_level);
      break;
    default: return 1;
  }

  do {
    e->x = rand() % MAP_WI;
    e->y = rand() % MAP_HE;
    tries--;
  } while ((!map_step(e->x, e->y) || game.find_e(e->x, e->y)) &&
           tries >= 0);

  if (tries < 0) return 0;

  link_e(e);

  return 0;
}

static int spawn_player(void) {
  int tries = 50;

  game.player.max_hp += (short)(5 * (gen_level > 1));
  game.player.atk += (short)(2 * (gen_level > 1));
  
  do {
    game.player.x = rand() % MAP_WI;
    game.player.y = rand() % MAP_HE;
    tries--;
  } while ((!map_step(game.player.x, game.player.y) ||
            game.find_e(game.player.x, game.player.y) !=
            game.p_as_e()) &&
           tries >= 0);

  if (tries < 0) return 1;

  return 0;
}
  
int gen(void) {
  int x, y;

  gen_level++;

  game.running = 1;
  game.set_signals();
  
  for (y = 0; y < MAP_HE; y++) {
    for (x = 0; x < MAP_WI; x++) {
      if (x == 0 || y == 0 || y == MAP_HE-1 || x == MAP_WI-1) {
        map[y][x] = MAP_WALL;
      } else map[y][x] = MAP_FLOOR;
    }
  }

  if (spawn_e(EN_GOPNIK) ||
      spawn_e(EN_GOPNIK) ||
      spawn_i(IT_CHEKUSHKA) ||
      spawn_i(IT_SEEDS) ||
      spawn_player()) return 1;

  return 0;
}
