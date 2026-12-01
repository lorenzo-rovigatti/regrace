/*
 * Grace - GRaphing, Advanced Computation and Exploration of data
 *
 * Written in 2026 for regrace; see README.md.
 *
 *    This program is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 */

/*
 * Symbol shapes: the shape each symbol number (SYM_CIRCLE ... SYM_SPLAT)
 * is drawn with. Project files store the numbers only, so the mapping is
 * a user preference, read from a file by all the executables.
 */

#ifndef __SYMBOLS_H_
#define __SYMBOLS_H_

/* the shapes of the original symbols have the same values as SYM_* */
#define SHAPE_PENTAGON       12
#define SHAPE_PENTAGON_DOWN  13
#define SHAPE_HEXAGON        14
#define SHAPE_OCTAGON        15
#define SHAPE_STAR5          16
#define SHAPE_ASTERISK       17
#define SHAPE_PLUS_FILLED    18

#define NUMBER_OF_SHAPES     19

/* symbol numbers whose shape can be changed */
#define FIRST_MAPPED_SYM     SYM_CIRCLE
#define LAST_MAPPED_SYM      SYM_SPLAT

int is_mappable_shape(int shape);
char *shape_name(int shape);
char *shape_key(int shape);
int shape_by_key(const char *key);

int symbol_shape(int sym);
int set_symbol_shape(int sym, int shape);
void reset_symbol_shapes(void);
int symbol_shapes_are_default(void);

char *symbol_map_file(void);
int load_symbol_map(void);
int save_symbol_map(void);

#endif /* __SYMBOLS_H_ */
