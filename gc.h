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

#ifndef GC_H
#define GC_H

#include <stddef.h>

/* GC Object's helper */
typedef void (*gc_handler)(void*, int);

/* GC Object */
typedef struct gc_obj {
  struct gc_obj* next;
  struct gc_obj* next_root;
  gc_handler helper;
  int marked;
} gc_obj;


/* Allocate GC memory */
void* gcmalloc(size_t siz);

/* Allocate raw memory */
void* gcralloc(size_t siz);

/* Set GC Object's helper */
void gc_set(void* p, gc_handler func);

/* Run GC */
void gc_run(void);

/* Set GC root */
void gc_sroot(void* p);

/* Get GC root */
void* gc_root(void);

/* Mark GC Object */
void gc_mark(void* p);

/* Initialize GC frame */
#define gc_init()   gc_obj* gc__saved = gc_root();

/* Restore GC frame */
#define gc_deinit() gc_sroot(gc__saved)

/* Reset all GC roots */
#define gc_reset()  gc_sroot(NULL)

#endif /* GC_H */
