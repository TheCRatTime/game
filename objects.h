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

#ifndef OBJECTS_H
#define OBJECTS_H

/* Game item */
typedef struct item {
  struct item* next;
  short x, y, type;
} item;

/* Game player */
typedef struct player {
  item* inventory;
  item* right_hand;
  short heal_counter, max_hp, x, y, hp, atk;
  short pray_counter;
} player;

/* Game entity */
typedef struct entity {
  struct entity* next;
  item* inventory;
  item* right_hand;
  short x, y, hp, atk, type;
} entity;

/* Enitity player */
#define EN_PLAYER 1

/* Entity gopnik */
#define EN_GOPNIK 2

/* Item chekushka */
#define IT_CHEKUSHKA 1

/* Item seeds */
#define IT_SEEDS 2

/* Item apple */
#define IT_APPLE 3

/* Item iron stick */
#define IT_IRON_STICK 4

/* Make entity */
entity* make_e(void);

/* Make item */
item* make_i(void);

/* Get item icon. */
char icon_i(item* i);

/* Get enemy icon */
char icon_e(entity* e);

/* Get player icon */
char icon_p(void);

/* Get item name as string. */
char* name_i(item* i);

/* Get enemy name as string */
char* name_e(entity* e);

/* Link enemy to the map. */
void link_e(entity* e);

/* Link item to the map. */
void link_i(item* i);

/* Calculate power of item. */
short pow_i(item* i);

#endif /* OBJECTS_H */
