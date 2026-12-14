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

#include <signal.h>
#include <stdlib.h>

static void game_helper(void* p, int mode) {
  (void)p;

  if (mode == 0) {
    gc_mark(game.player.inventory);
    gc_mark(game.player.right_hand);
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

static entity* player_as_entity(void) {
  static entity e;
  e.atk = game.player.atk;
  e.hp = game.player.hp;
  e.inventory = game.player.inventory;
  e.right_hand = game.player.right_hand;
  e.next = NULL;
  e.type = EN_PLAYER;
  e.x = game.player.x;
  e.y = game.player.y;
  return &e;
}

static entity* find_entity(int x, int y) {
  entity* cur = game.entities;

  if (game.player.x == x &&
      game.player.y == y) return player_as_entity();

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
  return (dx*dx + dy*dy) <= FOV_RANGE*FOV_RANGE;
}

static short calc_strength(entity* e) {
  /* In pow_i() function i checks before using and returns
    0 if i == NULL. (See: objects.c) */
  return e->atk + pow_i(e->right_hand);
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
    e2->hp -= calc_strength(e);
    
    if (e2->type == EN_PLAYER) {
      msgf("%s attack you!", name_e(e));

      /* e2 gave as fake entity struct, need to change real
         player HP. */
      game.player.hp -= calc_strength(e);
    } else if (e->type == EN_PLAYER) {
      msgf("You attack %s!", name_e(e2));
    } else {
      msgf("%s attack %s!", name_e(e), name_e(e2));
    }
    
    return 1;
  } else if (!map_step(tx, ty)) {
    return 0;
  }

  if (e->type != EN_PLAYER) {
    e->x = tx;
    e->y = ty;
  } else {
    game.player.x = tx;
    game.player.y = ty;
  }

  return 1;
}

static int drop_item(entity* e) {
  item* i;
  item* saved;
  
  if (!e || !e->inventory) return 0;

  i = e->inventory;
  saved = i->next;
  
  i->x = e->x;
  i->y = e->y;
  
  i->next = game.items;
  game.items = i;
  e->inventory = saved;

  return 1;
}

static void kill_entity(entity** e) {
  msgf("Killed %s!", name_e(*e));
  
  while (drop_item(*e));

  if ((*e)->right_hand) {
    item* w = (*e)->right_hand;
    w->x = (*e)->x;
    w->y = (*e)->y;
    
    (*e)->right_hand = NULL;
    
    w->next = game.items;
    game.items = w;
  }
  
  *e = (*e)->next;
}

static void move_enemies(void) {
  entity** e = &game.entities;

  while (*e) {
    int dx = abs(game.player.x - (*e)->x);
    int dy = abs(game.player.y - (*e)->y);

    if ((*e)->hp <= 0) {
      kill_entity(e);
      continue;
    }
    
    if (!fov_range(dx, dy) || (dx == 0 && dy == 0)) {
      e = &(*e)->next;
      continue;
    }

    if (dx > dy)
      do_step(*e, game.player.x - (*e)->x < 0 ?
              MOVE_LEFT : MOVE_RIGHT);
    else 
      do_step(*e, game.player.y - (*e)->y < 0 ?
              MOVE_UP : MOVE_DOWN);
      
    if ((*e)->hp <= 0) {
      kill_entity(e);
      continue;
    }

    e = &(*e)->next;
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
  {NULL, NULL, 5, 25, -1, -1, 25, 5, 0},
  NULL,
  NULL,
  find_entity,
  find_item,
  player_as_entity,
  move_enemies,
  set_signals,
  1,
  0
};

