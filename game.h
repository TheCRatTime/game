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

#ifndef GAME_H
#define GAME_H

#include "objects.h"

struct game {
  player player;
  entity* entities;
  item* items;
  entity* (*find_e)(int, int);
  item* (*find_i)(int, int);
  entity* (*p_as_e)(void);
  void (*move_enemies)(void);
  void (*set_signals)(void);
  unsigned long turn;
  int running;
};

extern struct game game;

/* Link game struct to GC */
int game2gc(void);

#define MOVE_LEFT  'h'
#define MOVE_RIGHT 'l'
#define MOVE_UP    'k'
#define MOVE_DOWN  'j'

/* Do step as e */
int do_step(entity* e, int move);

#endif /* GAME_H */
