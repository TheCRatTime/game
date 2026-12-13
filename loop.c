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
#include "gen.h"
#include "logic.h"
#include "loop.h"
#include "screen.h"

#include <stdio.h>

#define BREAK    1
#define NOT_DRAW 2
#define OK       0

static void game_turn(void) {
  heal();
  game.move_enemies();
  gc_run();

  game.turn++;
}

static int game_step(void) {
  int input;

  if (game.running == 0 || game.player.hp <= 0) {
    msg("Game over!");
    return BREAK;
  }

  input = getchar();
  
  if (input == 'q' || input == EOF) {
    game.running = 0;
    return NOT_DRAW;
  }
  
  if (input == '\n') return NOT_DRAW;

  /* If input isn't a comma, grab() won't be executed. */
  if (input == ',' && !grab()) return NOT_DRAW;
  else if (input == ',') {
    /* Do step if we grab item. */
    game_turn();
    return OK;
  }

  if (input == 'd' && drop()) return OK;
  else if (input == 'd') {
    game_turn();
    return OK;
  }
  
  if (input == 'a' && apply()) return OK;
  else if (input == 'a') {
    game_turn();
    return OK;
  }
  
  if (input == '#' && spec()) return OK;
  else if (input == '#') {
    game_turn();
    return OK;
  }

  if (input == 'i') { show_i(); return OK; }

  if (!do_step(game.p_as_e(), input) && input != '.') return NOT_DRAW;

  game_turn();

  if (game.entities == NULL) {
    msg("Level up!");
    return gen() ? BREAK : OK;
  }

  return OK;
}

int g_loop(void) {
  if (game2gc()) return 1;
  draw();
  
  for (;;) {
    int code = game_step();

    if (code == BREAK) break;
    if (code != NOT_DRAW) draw();
  }

  return 0;
}
