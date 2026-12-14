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

static void entity_helper(void* p, int mode) {
  if (p && !mode) {
    gc_mark(((entity*)p)->inventory);
    gc_mark(((entity*)p)->right_hand);
    gc_mark(((entity*)p)->next);
  }
}

entity* make_e(void) {
  entity* ret = (entity*)gcralloc(sizeof(entity));
  if (ret) {
    ret->x = -1;
    ret->y = -1;

    gc_set(ret, entity_helper);
  }

  return ret;
}

static void item_helper(void* p, int mode) {
  if (p && !mode) {
    gc_mark(((item*)p)->next);
  }
}

item* make_i(void) {
  item* ret = (item*)gcralloc(sizeof(item));

  gc_set(ret, item_helper);

  return ret;
}

char icon_i(item* i) {
  if (i) {
    switch (i->type) {
      case IT_CHEKUSHKA: return 'u';
      case IT_SEEDS: return 's';
      case IT_IRON_STICK: return '/';
      case IT_APPLE: return 'a';
      default: return '?';
    }
  } else return '?';
}

char* name_i(item* i) {
  if (i) {
    switch (i->type) {
      case IT_CHEKUSHKA: return "chekushka";
      case IT_SEEDS: return "seeds";
      case IT_IRON_STICK: return "iron stick";
      case IT_APPLE: return "apple";
      default: return "some item";
    }
  } else return "some item";
}

char icon_e(entity* e) {
  if (e) {
    switch (e->type) {
      case EN_PLAYER: return '@'; 
      case EN_GOPNIK: return 'g';
      default: return '?';
    }
  } else return '?';
}

char* name_e(entity* e) {
  if (e) {
    switch (e->type) {
      case EN_PLAYER: return "Player"; 
      case EN_GOPNIK: return "Gopnik";
      default: return "Someone";
    }
  } else return "Someone";
}

char icon_p(void) { return '@'; }

void link_e(entity *e) {
  if (e) {
    e->next = game.entities;
    game.entities = e;
  }
}

void link_i(item *i) {
  if (i) {
    i->next = game.items;
    game.items = i;
  }
}

short pow_i(item *i) {
  if (!i) return 0;

  switch (i->type) {
    case IT_IRON_STICK:
      return 3;
    default: return 0;
  }
}
