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

#ifndef SCREEN_H
#define SCREEN_H

#include <stdarg.h>

/* Wall on the map */
#define MAP_WALL '#'

/* Floor on the map */
#define MAP_FLOOR '.'

/* Map width */
#define MAP_WI 60

/* Map height */
#define MAP_HE 20

/* Map */
extern char map[MAP_HE][MAP_WI];

/* Is index valid */
int map_can(int x, int y);

/* Can step on */
int map_step(int x, int y);

/* Print message */
void msg(const char* s);

/* Print formatted message */
void msgf(const char* fmt, ...);

/* msgf's va_list version */
void vmsgf(const char* fmt, va_list ap);

/* Print message, but not print newline */
void nmsg(const char* s);

/* Print formatted message, but not print newline */
void nmsgf(const char* fmt, ...);

/* nmsgf's va_list version */
void vnmsgf(const char* fmt, va_list ap);

/* Draw screen */
void draw(void);

#endif /* SCREEN_H */
