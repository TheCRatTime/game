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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
  
  if (!found) {
    msg("There is nothing here");
    return 0;
  }

  nmsg("Get ");

  while (found) {
    give_player(found);
    
    nmsgf("%s", name_i(found));
    
    found = game.find_i(game.player.x, game.player.y);
    if (found && found->next && found->next->next == NULL) {
      nmsg(" and ");
    } else if (found && found->next) {
      nmsg(", ");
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

int drop(void) {
  unsigned long i = 0;
  unsigned long need = 0;
  int c = '\0';
  item* cur;
  char buf[32] = {0};
  char* end;
  size_t len;
  item* prev = NULL;
  char* p;

  if (!game.player.inventory) {
    msg("Haven't items to drop");
    return 1;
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

  nmsg(".\nWhat do you want to drop? ");

get_another_input:
  p = buf;
  if (!fgets(buf, sizeof(buf), stdin)) return 1;

  len = strlen(buf);
  if (buf[len-1] != '\n') {
    while (c != EOF && c != '\n') c = getchar();
  }

  while (*p && !isdigit((unsigned char)*p)) p++;
  if (!(*p)) goto get_another_input;

  errno = 0;
  need = strtoul(p, &end, 0);
  
  if (end == p) {
    msg("Expected digit");
    return 1;
  } else if (errno == ERANGE) {
    msg("Too long digit (overflow)");
    return 1;
  } else if (errno) {
    msg("Some strtoul() error");
    return 1;
  } else if (need > i) {
    msg("Too long digit (haven't item)");
    return 1;
  } else if (need == 0) {
    msgf("Items are from 1 to %lu", i);
    return 1;
  }

  i = 0;
  cur = game.player.inventory;
  
  while (++i != need && cur) {
    prev = cur;
    cur = cur->next;
  }

  if (i != need || !cur) {
    msg("Can't seek item");
    return 1;
  }

  if (prev) {
    prev->next = cur->next;
  } else {
    game.player.inventory = cur->next;
  }

  cur->x = game.player.x;
  cur->y = game.player.y;

  link_i(cur);

  msgf("There is %s on the floor", name_i(cur));
  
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
    default: msg("Nothing happens");
  }
}

int apply(void) {
  unsigned long i = 0;
  unsigned long need = 0;
  int c = '\0';
  item* cur;
  char buf[32] = {0};
  char* end;
  size_t len;
  item* prev = NULL;
  char* p;

  if (!game.player.inventory) {
    msg("Haven't items to apply");
    return 1;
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

  nmsg(".\nWhat do you want to apply? ");

get_another_input:
  p = buf;
  if (!fgets(buf, sizeof(buf), stdin)) return 1;

  len = strlen(buf);
  if (buf[len-1] != '\n') {
    while (c != EOF && c != '\n') c = getchar();
  }

  while (*p && !isdigit((unsigned char)*p)) p++;
  if (!(*p)) goto get_another_input;

  errno = 0;
  need = strtoul(p, &end, 0);
  
  if (end == p) {
    msg("Expected digit");
    return 1;
  } else if (errno == ERANGE) {
    msg("Too long digit (overflow)");
    return 1;
  } else if (errno) {
    msg("Some strtoul() error");
    return 1;
  } else if (need > i) {
    msg("Too long digit (haven't item)");
    return 1;
  } else if (need == 0) {
    msgf("Items are from 1 to %lu", i);
    return 1;
  }

  i = 0;
  cur = game.player.inventory;
  
  while (++i != need && cur) {
    prev = cur;
    cur = cur->next;
  }

  if (i != need || !cur) {
    msg("Can't seek item");
    return 1;
  }

  if (prev) {
    prev->next = cur->next;
  } else {
    game.player.inventory = cur->next;
  }

  apply_item(cur);
  
  return 0;
}
