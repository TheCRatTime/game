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
  
  if (!cur && !game.player.right_hand) {
    msg("Haven't any items");
    return;
  }

  nmsg("There ");
  if (cur && cur->next == NULL) {
    nmsgf("is only %s in your inventory", name_i(cur));
    
    if (game.player.right_hand) {
      nmsgf(" and %s in your right hand", name_i(game.player.right_hand));
    }
    
    msg(".");
    return;
  }

  if (cur) nmsg("are ");

  while (cur) {
    nmsgf("%s", name_i(cur));

    if (cur->next && cur->next->next == NULL) {
      nmsg(" and ");
    } else if (cur->next) {
      nmsg(", ");
    }
    
    cur = cur->next;
  }

  if (game.player.inventory) nmsg(" in your inventory");
  
  if (game.player.right_hand) {
    if (game.player.inventory) {
      nmsg(" and ");
    } else {
      nmsg("is only ");
    }
    
    nmsgf("%s in your right hand", name_i(game.player.right_hand));
  }

  msg(".");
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

static item* get_item(const char* desc, const char* err) {
  unsigned long i = 0;
  unsigned long need = 0;
  item* cur;
  char buf[32] = {0};
  char* end;
  size_t len;
  char* p;

  if (!game.player.inventory && !game.player.right_hand) {
    msg(err);
    return NULL;
  }

  cur = game.player.inventory;
  while (cur) {
    nmsgf("%lu=%s", ++i, name_i(cur));
    if (cur->next && cur->next->next == NULL &&
        !game.player.right_hand) {
      nmsg(" and ");
    } else if (cur->next) {
      nmsg(", ");
    }
    
    cur = cur->next;
  }

  if (game.player.right_hand) {
    if (i > 0) {
      nmsg(" and ");
    } else {
      nmsg("There is only ");
    }

    nmsgf("%lu=%s in your right hand", ++i, name_i(game.player.right_hand));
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
    if (i > 1) {
      msgf("Items are from 1 to %lu", i);
    } else {
      msgf("Only %s (1) in your inventory",
           name_i(game.player.inventory));
    }

    return NULL;
  }

  if (need == i && game.player.right_hand)
    return game.player.right_hand;

  i = 0;
  cur = game.player.inventory;
  
  while (++i != need && cur) {
    cur = cur->next;
  }

  if (i != need || !cur) {
    msg("Can't seek item");
    return NULL;
  }
  
  return cur;
}

static void cut_item(item* i) {
  item* cur = game.player.inventory;
  
  if (!i) return;

  if (i == game.player.right_hand) {
    game.player.right_hand = NULL;
    return;
  }

  if (i == cur) {
    game.player.inventory = i->next;
    return;
  }

  while (cur && cur->next != i) {
    cur = cur->next;
  }

  if (cur) {
    cur->next = i->next;
  }
}

int drop(void) {
  item* i = get_item("What do you want to drop?", "Haven't items to drop");
  
  if (!i) return 1;

  cut_item(i);
  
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

static int apply_item(item* i) {
  if (!i) return 1;

  switch (i->type) {
    case IT_CHEKUSHKA:
      msg("Feel warm.");
      heal_by(5);
      break;
    case IT_SEEDS:
      msg("Ate seeds.");
      heal_by(2);
      break;
    case IT_APPLE:
      msg("Ate apple");
      heal_by(4);
      break;
    default:
      msg("Nothing happens");
      return 1;
  }
  
  cut_item(i);

  return 0;
}

int apply(void) {
  item* i =
    get_item("What do you want to apply?", "Haven't items to apply");
  if (!i) return 1;

  return apply_item(i);
}

int wield(void) {
  item* w =
    get_item("What do you want to wield?", "Haven't items to wield");
  
  if (!w) return 1;

  switch (w->type) {
    case IT_IRON_STICK:
      if (game.player.right_hand == w) {
        msgf("Already wield %s!", name_i(w));
        return 1;
      }

      if (game.player.right_hand)
        give_player(game.player.right_hand);
      
      msgf("Wielded %s (+%hd ATK)", name_i(w), pow_i(w));

      game.player.right_hand = w;
      break;
    default:
      msgf("Cannot wield %s!", name_i(w));
      return 1;
  }

  cut_item(w);
  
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
  game.player.pray_counter = 200;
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

  msg("You begin praying to TheCRatTime...");
  
  game.turn += 3;
  sleep_s(2.0);
  
  msg("You finish your prayer");
  sleep_s(1.0);

  if (game.player.hp < 5 && game.player.pray_counter < 50) {
    msg("You hear a voice...");
    sleep_s(1.0);
    
    msg("- \"Chekushka begin\"");
    sleep_s(1.0);
    
    pray_its_chekushka();
    pray_kill_next_to();
    
    msg("You feel better. You found many chekushka in your inventory.");
    reset_pray();
    
    sleep_s(1.0);
  } else if (game.player.hp < 9 && game.player.pray_counter < 50) {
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
  } else if (game.player.pray_counter <= 100) {
    msg("Nothing happens.");
    reset_pray();
    sleep_s(1.0);
  } else {
    msg("You hear a voice...");
    sleep_s(1.0);
    msg("- \"Aborted (human dumped)\"");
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
     1 || 0 || 0 || 0 == 1
     
     Command was. Another: '#garbage'
     0 || 0 || 0 || 0 == 0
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
  if (game.player.pray_counter < 0)
    game.player.pray_counter = 0;
  else if (game.player.pray_counter > 0)
    game.player.pray_counter--;
}

static void print_endline(void) {
  char buf[128] = {0};
  int i = 0;
  int max = (MAP_WI > 128 ? 128 : MAP_WI);
  
  for (; i < max; i++) {
    buf[i] = '-';
  }

  msg(buf);
}

void help(void) {
  msg("h, j, k, l = go left/down/up/right");
  msg("a - apply item");
  msg("d - drop item");
  msg("w - wield item");
  msg("# - use other commands");
  msg("  #pray - pray to TheCRatTime");
  msg("  #spawn - spawn gopnik with chekushka and seeds (10 HP, 2 ATK)");
  msg("  #give - give to playet chekushka and seeds");
  msg("On the map: #e -> entity, #i -> item");
  msg("@ - YOU #e");
  msg("g - gopnik #e");
  msg("a - apple #i");
  msg("u - chekushka #i");
  msg("s - seeds #i");
  msg("/ - iron stick #i");
  msg("How to fight: go to the enemy (if enemy "
      "is on right, go to the right)");
  msg("More about pray: after praying, the timer for 200 steps for "
      "starts, if timer > 100, will be attack or kill you, if "
      "<= 100 but > 50, nothing happens, if timer < 50 and hp < 9"
      " TheCRatTime will helps, but if hp > 9 nothing happens.");
  msg("");
  msg("After every praying the timer is resets to 200.");
  print_endline();
}
