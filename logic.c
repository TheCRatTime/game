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
#include "logic.h"
#include "objects.h"
#include "screen.h"

#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void give_player(item* i) {
  item* prev = NULL;
  item* cur = game.items;
  
  if (!i) return;

  while (cur && cur != i) {
    prev = cur;
    cur = cur->next;
  }

  if (prev) {
    prev->next = i->next;
  } else {
    game.items = i->next;
  }

  i->next = game.player.inventory;
  game.player.inventory = i;
}

int grab(void) {
  item* found = game.find_i(game.player.x, game.player.y);
  item* found2 = NULL;
  
  if (!found) {
    msg("There is nothing here");
    return 0;
  }

  nmsg("Get ");
  give_player(found);
  nmsgf("%s", name_i(found));

  while (found) {
    found = game.find_i(game.player.x, game.player.y);
    
    if (found) {
      give_player(found);
      found2 = game.find_i(game.player.x, game.player.y);
      
      if (found2 == NULL) {
        nmsgf(" and ");
      } else {
        give_player(found2);
        nmsgf(", ");
      }

      nmsgf("%s", name_i(found));
    }
  }

  msg(".");

  return 1;
}

void show_i(void) {
  item* cur = game.player.inventory;
  
  if (!cur) {
    msg("Haven't any items");
    return;
  }

  nmsg("There ");
  if (cur->next == NULL) {
    nmsgf("is only %s in your inventory\n", name_i(cur));
    return;
  }

  nmsg("are ");

  while (cur) {
    nmsgf("%s", name_i(cur));

    if (cur->next && cur->next->next == NULL) {
      nmsg(" and ");
    } else if (cur->next) {
      nmsg(", ");
    }
    
    cur = cur->next;
  }

  msg(" in your inventory");
}

void heal(void) {
  if (game.player.heal_counter <= 0) {
    if (game.player.hp < game.player.max_hp) game.player.hp++;
    game.player.heal_counter = 6; /* this is will be 5 next line. */
  }

  game.player.heal_counter--;
}

static void skip_garbage_input(void) {
  int c = '\0';
  while (c != EOF && c != '\n') c = getchar();
}

static item* pop_item(const char* desc, const char* err) {
  unsigned long i = 0;
  unsigned long need = 0;
  item* cur;
  char buf[32] = {0};
  char* end;
  size_t len;
  item* prev = NULL;
  char* p;

  if (!game.player.inventory) {
    msg(err);
    return NULL;
  }

  cur = game.player.inventory;
  while (cur) {
    nmsgf("%lu=%s", ++i, name_i(cur));
    if (cur->next && cur->next->next == NULL) {
      nmsg(" and ");
    } else if (cur->next) {
      nmsg(", ");
    }
    
    cur = cur->next;
  }

  nmsgf(".\n%s ", desc);

get_another_input:
  p = buf;
  if (!fgets(buf, sizeof(buf), stdin)) return NULL;

  len = strlen(buf);
  if (len > 0 && buf[len-1] != '\n') {
    skip_garbage_input();
  }

  while (*p && !isdigit((unsigned char)*p)) p++;
  if (!(*p)) goto get_another_input;

  errno = 0;
  need = strtoul(p, &end, 0);
  
  if (end == p) {
    msg("Expected digit");
    return NULL;
  } else if (errno == ERANGE) {
    msg("Too long digit (overflow)");
    return NULL;
  } else if (errno) {
    msg("Some strtoul() error");
    return NULL;
  } else if (need > i) {
    msg("Too long digit (haven't item)");
    return NULL;
  } else if (need == 0) {
    msgf("Items are from 1 to %lu", i);
    return NULL;
  }

  i = 0;
  cur = game.player.inventory;
  
  while (++i != need && cur) {
    prev = cur;
    cur = cur->next;
  }

  if (i != need || !cur) {
    msg("Can't seek item");
    return NULL;
  }

  if (prev) {
    prev->next = cur->next;
  } else {
    game.player.inventory = cur->next;
  }
  
  return cur;
}

int drop(void) {
  item* i = pop_item("What do you want to drop?", "Haven't items to drop");
  
  if (!i) return 1;
  
  i->x = game.player.x;
  i->y = game.player.y;

  link_i(i);

  msgf("There is %s on the floor", name_i(i));

  return 0;
}

static void heal_by(int n) {
  game.player.hp += n;
  game.player.heal_counter = 5;
  if (game.player.hp > game.player.max_hp)
    game.player.hp = game.player.max_hp;
}

static void apply_item(item* i) {
  if (!i) return;

  switch (i->type) {
    case IT_CHEKUSHKA:
      msg("Feel warm.");
      heal_by(5);
      break;
    case IT_SEEDS:
      msg("Ate seeds.");
      heal_by(2);
      break;
    default: msg("Nothing happens");
  }
}

int apply(void) {
  item* i =
    pop_item("What do you want to apply?", "Haven't items to apply");
  if (!i) return 1;

  apply_item(i);
  
  return 0;
}

static int spec_spawn(char* input) {
  entity* e;
  item* i;
  item* i2;
  int tries = 50;
  
  if (strcmp(input, "spawn")) return 0;

  e = make_e();
  if (!e) return 1;

  i = make_i();
  if (!i) return 1;
  
  i2 = make_i();
  if (!i2) return 1;

  e->atk = 2;
  e->type = EN_GOPNIK;
  e->hp = 10;

  i->next = i2;
  i->type = IT_CHEKUSHKA;
  i2->type = IT_SEEDS;

  i2->next = e->inventory;
  e->inventory = i;

  do {
    e->x = rand() % MAP_WI;
    e->y = rand() % MAP_HE;
    tries--;
  } while ((!map_step(e->x, e->y) || game.find_e(e->x, e->y)) &&
           tries >= 0);

  if (tries < 0) return 1;

  link_e(e);

  return 1;
}

static int spec_give(char* input) {
  item* i;
  item* i2;

  if (strcmp(input, "give")) return 0;

  i = make_i();
  if (!i) return 1;
  
  i2 = make_i();
  if (!i2) return 1;

  i->type = IT_CHEKUSHKA;
  i2->type = IT_SEEDS;

  i->next = i2;

  i2->next = game.player.inventory;
  game.player.inventory = i;
  
  return 1;
}

static void reset_pray(void) {
  game.player.prey_counter = 200;
}

static void sleep_s(double n) {
  time_t start;
  
  time(&start);
  while (difftime(time(NULL), start) < n);
}

static void pray_heal(void) {
  item* i = make_i();
  item* i2 = make_i();

  if (!i || !i2) {
    msg("- \"Sorry, human\"");
    raise(SIGTERM);
    msg("- \"Sorry again\"");
    abort();
  }

  /* Give chekushka and seeds to player */
  i->type = IT_CHEKUSHKA;
  i->next = i2;
  i2->type = IT_SEEDS;
  i2->next = game.player.inventory;
  game.player.inventory = i;

  /* Heal and give +5 max HP */
  game.player.max_hp += 5;
  game.player.hp = game.player.max_hp;
}

static void pray_attack(void) {
  if (game.player.hp <= 10) {
    msg("- \"Segmentation fault\"");
    game.player.hp = 0;
  } else {
    msg("- \"Memory/HP leak\"");
    game.player.hp /= 2;
  }
}

static void pray_its_chekushka(void) {
  int i = 0;
  
  for (; i < 5; i++) {
    item* it = make_i();
    if (!it) {
      msg("- \"Sorry, human\"");
      raise(SIGTERM);
      msg("- \"Sorry again\"");
      abort();
    }

    it->type = IT_CHEKUSHKA;
    it->next = game.player.inventory;
    game.player.inventory = it;
  }

  /* Heal and give +5 max HP */
  game.player.max_hp += 5;
  game.player.hp = game.player.max_hp;
}

static int spec_die(char* input) {
  if (strcmp(input, "die")) return 0;
  game.player.hp = -1;
  return 1;
}

static void pray_kill_next_to(void) {
  int x, y;

  for (y = -2; y <= 2; y++) {
    for (x = -2; x <= 2; x++) {
      entity* e = game.find_e(game.player.x+x, game.player.y+y);
      if (e && e->type != EN_PLAYER) {
        msgf("TheCRatTime kill %s near to you!", name_e(e));
        e->atk = 0;
        e->hp = 0;
      }
    }
  }
}

static int spec_pray(char* input) {
  if (strcmp(input, "pray")) return 0;

  msg("You begin preying to TheCRatTime...");
  game.turn += 3;
  sleep_s(3.0);
  msg("You finish your prayer");
    sleep_s(1.0);

  if (game.player.hp < 5 && game.player.prey_counter < 100) {
    msg("You hear a voice...");
    sleep_s(1.0);
    msg("- \"Chekushka begin\"");
    sleep_s(1.0);
    pray_its_chekushka();
    pray_kill_next_to();
    msg("You feel better. You found many chekushka in your inventory.");
    reset_pray();
    sleep_s(1.0);
  } else if (game.player.hp < 9 && game.player.prey_counter < 100) {
    msg("You hear a voice...");
    sleep_s(1.0);
    msg("- \"..human not equals NULL, continue...\"");
    sleep_s(1.0);
    pray_heal();
    pray_kill_next_to();
    msg("You feeling better. You found chekushka "
        "and seeds in your inventory.");
    reset_pray();
    sleep_s(1.0);
  } else if (game.player.prey_counter <= 100) {
    msg("Nothing happens.");
    reset_pray();
    sleep_s(1.0);
    return 1;
  } else {
    msg("You hear a voice...");
    sleep_s(1.0);
    msg("- \"Aborted (human dumped)\"");
    sleep_s(1.0);
    pray_attack();
    reset_pray();
    sleep_s(1.0);
  }

  return 1;
}

int spec(void) {
  char cmd[64] = {0};
  size_t len = 0;
  int was = 0;

  if (!fgets(cmd, sizeof(cmd), stdin)) return 1;

  len = strlen(cmd);
  
  if (len > 0 && cmd[len-1] != '\n')
    skip_garbage_input();
  else if (len > 0)
    cmd[len-1] = '\0';

  /* Without if.
     Example: wrote '#spawn'
     1 || 0 || 0== 1
     
     Command was. Another: '#garbage'
     0 || 0 || 0 == 0
     Command wasn't.
     Next will be executed IF previous command returns 0. */
  was = spec_spawn(cmd) || spec_give(cmd) || spec_pray(cmd) ||
        spec_die(cmd);
  if (!was) {
    msg("Invalid command");
    return 1;
  }

  return 0;
}

void decpray(void) {
  if (game.player.prey_counter < 0)
    game.player.prey_counter = 0;
  else if (game.player.prey_counter > 0)
    game.player.prey_counter--;
}
