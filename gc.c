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

#include "gc.h"

#include <stdlib.h>

typedef union max_align {
  long l;
  double d;
  void* p;
  void (*f)(void);
} max_align;

#define gc_align(x)  \
  ((size_t)((((size_t)(x)) + (sizeof(max_align) - 1)) & \
    ~(sizeof(max_align)-1)))
#define gc_to_obj(x) \
  ((gc_obj*)(void*)((char*)(x) - gc_align(sizeof(gc_obj))))
#define gc_to_ptr(x) \
  ((void*)((char*)(x) + gc_align(sizeof(gc_obj))))

static gc_obj* gc_roots = NULL;
static gc_obj* gc_all = NULL;

void gc_mark(void* p) {
  if (p && !gc_to_obj(p)->marked) {
    gc_to_obj(p)->marked = 1;
    if (gc_to_obj(p)->helper)
      gc_to_obj(p)->helper(p, 0);
  }
}

void* gc_root(void) {
  if (gc_roots) return gc_to_ptr(gc_roots);
  return NULL;
}

void gc_sroot(void* p) {
  if (p) gc_roots = gc_to_obj(p);
  else gc_roots = NULL;
}

void* gcralloc(size_t siz) {
  gc_obj* ret;
  
  if (!siz) return NULL;

  ret = (gc_obj*)calloc(1, gc_align(sizeof(gc_obj)) + siz);
  if (!ret) return NULL;

  ret->marked = 0;
  ret->helper = NULL;
  ret->next = gc_all;
  gc_all = ret;
  ret->next_root = NULL;

  return gc_to_ptr(ret);
}

void* gcmalloc(size_t siz) {
  void* ret = gcralloc(siz);
  if (ret) {
    gc_to_obj(ret)->next_root = gc_roots;
    gc_sroot(ret);
  }

  return ret;
}

void gc_set(void* p, gc_handler func) {
  if (p) {
    gc_to_obj(p)->helper = func;
  }
}

static void gc_markup(void) {
  gc_obj* cur = gc_roots;

  while (cur) {
    cur->marked = 1;
    if (cur->helper) {
      cur->helper(gc_to_ptr(cur), 0);
    }
    
    cur = cur->next_root;
  }
}

static void gc_sweep(void) {
  gc_obj** cur = &gc_all;

  while (*cur) {
    if (!(*cur)->marked) {
      gc_obj* saved = *cur;
      *cur = (*cur)->next;
      
      if (saved->helper)
        saved->helper(gc_to_ptr(saved), 1);

      free(saved);
      continue;
    }

    (*cur)->marked = 0;
    cur = &(*cur)->next;
  }
}

void gc_run(void) {
  gc_markup();
  gc_sweep();
}
