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
#include "objects.h"
#include "screen.h"

#include <stdlib.h>
#include <string.h>

#include <signal.h>

static void game_helper(void* p, int mode) {
  (void)p;

  if (mode == 0) {
    gc_mark(game.player.inventory);
    gc_mark(game.entities);
    gc_mark(game.items);
  }
}

int game2gc(void) {
  void* dummy = gcmalloc(8);
  if (!dummy) return 1;

  gc_set(dummy, game_helper);
  return 0;
}

static entity* find_entity(int x, int y) {
  entity* cur = game.entities;

  if (game.player.x == x &&
      game.player.y == y) return &game.player;

  while (cur) {
    if (cur->x == x && cur->y == y) return cur;
    cur = cur->next;
  }
  
  return NULL;
}

static item* find_item(int x, int y) {
  item* cur = game.items;

  while (cur) {
    if (cur->x == x && cur->y == y) return cur;
    cur = cur->next;
  }
  
  return NULL;
}

#define FOV_RANGE 6

static int fov_range(int dx, int dy) {
  return (dx + dy) <= FOV_RANGE*FOV_RANGE;
}

int do_step(entity* e, int move) {
  entity* e2 = NULL;
  short tx, ty;

  if (!e) return 0;

  tx = e->x; 
  ty = e->y;

  switch (move) {
    case MOVE_LEFT:
      tx--;
      break;
    case MOVE_RIGHT:
      tx++;
      break;
    case MOVE_UP:
      ty--;
      break;
    case MOVE_DOWN:
      ty++;
      break;
    default: return 0;
  }

  if (!map_can(tx, ty))
    return 0;

  e2 = game.find_e(tx, ty);
  if (e2) {
    e2->hp -= e->atk;
    
    if (e2 == &game.player) {
      msgf("%s attack you!", name_e(e));
    } else {
      msgf("Attack %s!", name_e(e));
    }
    
    return 1;
  } else if (!map_step(tx, ty)) {
    return 0;
  }

  e->x = tx;
  e->y = ty;

  return 1;
}

static void move_enemies(void) {
  entity* prev = NULL;
  entity* e = game.entities;

  for (; e; e = e->next) {
    int dx = abs(game.player.x - e->x);
    int dy = abs(game.player.y - e->y);

    if (e->hp <= 0) {
      msgf("Killed %s!", name_e(e));
      if (prev) {
        prev->next = e->next;
      } else {
        game.entities = e->next;
      }

      continue;
    }
    
    if (!fov_range(dx, dy) || (dx == 0 && dy == 0)) {
      prev = e;
      continue;
    }

    if (dx > dy)
      do_step(e, game.player.x - e->x < 0 ?
              MOVE_LEFT : MOVE_RIGHT);
    else 
      do_step(e, game.player.y - e->y < 0 ?
              MOVE_UP : MOVE_DOWN);
      
    prev = e;
  }
}

static void signal_exit(int s) {
  ((void)s);
  exit(EXIT_FAILURE);
}

/* At exit we don't need to clean memory, but I
   run GC anyway. */
static void signal_gc(int s) {
  ((void)s);
  gc_reset();
  gc_run();
  exit(EXIT_FAILURE);
}

static void set_signals(void) {
  signal(SIGILL, signal_exit);
  signal(SIGINT, signal_gc);
  signal(SIGTERM, signal_gc);
  signal(SIGSEGV, signal_exit);
  signal(SIGABRT, SIG_DFL);
  signal(SIGFPE, signal_gc);
}

struct game game = {
  {NULL, NULL, -1, -1, 1, 25, 5, EN_PLAYER},
  NULL,
  NULL,
  find_entity,
  find_item,
  move_enemies,
  set_signals,
  1,
  0
};

