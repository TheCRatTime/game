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
#include "gc.h"
#include "loop.h"
#include "objects.h"
#include "screen.h"

static int fake_gen(void) {
  int x, y;
  entity* enemy;
  entity* enemy2;
  item* chekushka;

  game.running = 1;
  game.set_signals();
  
  for (y = 0; y < MAP_HE; y++) {
    for (x = 0; x < MAP_WI; x++) {
      if (x == 0 || y == 0 || y == MAP_HE-1 || x == MAP_WI-1) {
        map[y][x] = MAP_WALL;
      } else map[y][x] = MAP_FLOOR;
    }
  }

  enemy = make_e();
  if (!enemy) return 1;

  enemy->atk = 2;
  enemy->hp = 10;
  enemy->type = EN_GOPNIK;
  enemy->x = 10;
  enemy->y = 10;

  enemy2 = make_e();
  if (!enemy2) return 1;

  enemy2->atk = 2;
  enemy2->hp = 10;
  enemy2->type = EN_GOPNIK;
  enemy2->x = 20;
  enemy2->y = 18;

  chekushka = make_i();
  if (!chekushka) return 1;

  /* Give chekushka to gopnik.
     If gopnik have killed, chekushka will be on the floor. */
  chekushka->type = IT_CHEKUSHKA;
  enemy->inventory = chekushka;

  game.player.x = 11;
  game.player.y = 15;

  link_e(enemy);
  link_e(enemy2);

  return 0;
}

int main(void) {
  int code;
  
  if (fake_gen()) {
    gc_reset();
    gc_run();
    return 1;
  }
  
  code = g_loop();

  gc_reset();
  gc_run();

  return code;
}
