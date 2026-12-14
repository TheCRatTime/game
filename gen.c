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

  i->type = rand() & 1 ? IT_CHEKUSHKA :
            rand() & 1 ? IT_SEEDS : IT_APPLE;
  e->type = (short)type;
  e->inventory = i;

  switch (e->type) {
    case EN_GOPNIK:
      e->hp = (short)(5 * gen_level);
      e->atk = (short)(1 * gen_level);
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

  if (gen_level == 1) {
    /* Giving to a player:
       - iron stick weapon
       - 2 chekushkas
       - 2 seeds
       - apple */
    item* w = make_i();
    item* i = make_i();
    item* i2 = make_i();
    item* i3 = make_i();
    item* i4 = make_i();
    item* i5 = make_i();
    
    if (!w || !i || !i2 || !i3 || !i4 || !i5) return 1;

    i->next = i2;
    i2->next = i3;
    i3->next = i4;
    i4->next = i5;
    i5->next = game.player.inventory;
    game.player.inventory = i;

    i->type = IT_CHEKUSHKA;
    i2->type = IT_APPLE;
    i3->type = IT_SEEDS;
    i4->type = IT_SEEDS;
    i5->type = IT_CHEKUSHKA;

    w->type = IT_IRON_STICK;
    game.player.right_hand = w;
  }

  game.player.max_hp += (short)(5 * (gen_level > 1));
  game.player.atk += (short)(2 * (gen_level > 1));
  
  if (map_step(game.player.x, game.player.y)) return 0;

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
      spawn_e(EN_GOPNIK) ||
      spawn_e(EN_GOPNIK) ||
      spawn_e(EN_GOPNIK) ||
      spawn_e(EN_GOPNIK) ||
      spawn_e(EN_GOPNIK) ||
      spawn_e(EN_GOPNIK) ||
      spawn_i(IT_CHEKUSHKA) ||
      spawn_i(IT_CHEKUSHKA) ||
      spawn_i(IT_CHEKUSHKA) ||
      spawn_i(IT_SEEDS) ||
      spawn_i(IT_SEEDS) ||
      spawn_i(IT_SEEDS) ||
      spawn_i(IT_SEEDS) ||
      spawn_i(IT_SEEDS) ||
      spawn_i(IT_APPLE) ||
      spawn_i(IT_APPLE) ||
      spawn_i(IT_APPLE) ||
      spawn_player()) return 1;

  return 0;
}
