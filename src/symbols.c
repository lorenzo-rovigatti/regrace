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
 *
 * Symbol shapes: the shape drawn for each symbol number, and the file
 * the mapping is stored in.
 *
 * The file is plain text, one "number = shape" line per symbol, e.g.
 *
 *     # regrace symbol shapes
 *     1 = pentagon
 *     2 = hexagon
 *
 * Symbols not listed keep their usual shape. It is read at startup by
 * xmgrace, gracebat and grace, from $GRACE_SYMBOLS if set (an empty
 * value means no file), else from the directory of the FLTK GUI
 * preferences: $XDG_CONFIG_HOME/grace or ~/.config/grace, and
 * ~/Library/Preferences/grace on macOS.
 *
 */

#include <config.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "defines.h"
#include "utils.h"
#include "symbols.h"
#include "protos.h"

#define SYMBOL_MAP_NAME "symbols.conf"

typedef struct {
    char *key;          /* in the file */
    char *name;         /* in the GUI */
} ShapeInfo;

static ShapeInfo shapes[NUMBER_OF_SHAPES] = {
    {"none",           "None"},
    {"circle",         "Circle"},
    {"square",         "Square"},
    {"diamond",        "Diamond"},
    {"triangle-up",    "Triangle up"},
    {"triangle-left",  "Triangle left"},
    {"triangle-down",  "Triangle down"},
    {"triangle-right", "Triangle right"},
    {"plus",           "Plus"},
    {"x",              "X"},
    {"star",           "Star"},
    {"char",           "Char"},
    {"pentagon",       "Pentagon"},
    {"pentagon-down",  "Pentagon down"},
    {"hexagon",        "Hexagon"},
    {"octagon",        "Octagon"},
    {"star5",          "5-point star"},
    {"asterisk",       "Asterisk"},
    {"plus-filled",    "Plus (filled)"}
};

/* shape of each symbol number; identity by default */
static int sym_shapes[MAXSYM] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

/* None and Char are not shapes a symbol number can be given */
int is_mappable_shape(int shape)
{
    return (shape >= 0 && shape < NUMBER_OF_SHAPES &&
        shape != SYM_NONE && shape != SYM_CHAR);
}

char *shape_name(int shape)
{
    if (shape < 0 || shape >= NUMBER_OF_SHAPES) {
        return "?";
    }
    return shapes[shape].name;
}

char *shape_key(int shape)
{
    if (shape < 0 || shape >= NUMBER_OF_SHAPES) {
        return "?";
    }
    return shapes[shape].key;
}

int shape_by_key(const char *key)
{
    int i;

    for (i = 0; i < NUMBER_OF_SHAPES; i++) {
        if (strcasecmp(shapes[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

/* the shape symbol number sym is drawn with; -1 for invalid numbers */
int symbol_shape(int sym)
{
    if (sym < 0 || sym >= MAXSYM) {
        return -1;
    }
    return sym_shapes[sym];
}

int set_symbol_shape(int sym, int shape)
{
    if (sym < FIRST_MAPPED_SYM || sym > LAST_MAPPED_SYM ||
        !is_mappable_shape(shape)) {
        return RETURN_FAILURE;
    }
    sym_shapes[sym] = shape;
    return RETURN_SUCCESS;
}

void reset_symbol_shapes(void)
{
    int i;

    for (i = 0; i < MAXSYM; i++) {
        sym_shapes[i] = i;
    }
}

int symbol_shapes_are_default(void)
{
    int i;

    for (i = 0; i < MAXSYM; i++) {
        if (sym_shapes[i] != i) {
            return FALSE;
        }
    }
    return TRUE;
}

/* the file the mapping is read from and saved to; NULL if none */
char *symbol_map_file(void)
{
    static char buf[GR_MAXPATHLEN];
    char *s, *home;

    if ((s = getenv("GRACE_SYMBOLS")) != NULL) {
        if (s[0] == '\0' || strlen(s) >= sizeof(buf)) {
            return NULL;
        }
        strcpy(buf, s);
        return buf;
    }

    home = getenv("HOME");
#ifdef __APPLE__
    if (home == NULL || home[0] == '\0') {
        return NULL;
    }
    if (snprintf(buf, sizeof(buf), "%s/Library/Preferences/grace/%s",
        home, SYMBOL_MAP_NAME) >= (int) sizeof(buf)) {
        return NULL;
    }
#else
    if ((s = getenv("XDG_CONFIG_HOME")) != NULL && s[0] != '\0') {
        if (snprintf(buf, sizeof(buf), "%s/grace/%s",
            s, SYMBOL_MAP_NAME) >= (int) sizeof(buf)) {
            return NULL;
        }
    } else {
        if (home == NULL || home[0] == '\0') {
            return NULL;
        }
        if (snprintf(buf, sizeof(buf), "%s/.config/grace/%s",
            home, SYMBOL_MAP_NAME) >= (int) sizeof(buf)) {
            return NULL;
        }
    }
#endif
    return buf;
}

/* read the mapping; a missing file means the default shapes */
int load_symbol_map(void)
{
    char *fn, line[256], key[64], msg[GR_MAXPATHLEN + 128];
    char *p, *q;
    FILE *fp;
    int lineno = 0, sym, shape, k, retval = RETURN_SUCCESS;

    reset_symbol_shapes();

    if ((fn = symbol_map_file()) == NULL ||
        (fp = fopen(fn, "r")) == NULL) {
        return RETURN_SUCCESS;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        lineno++;
        p = line;
        while (isspace((unsigned char) *p)) {
            p++;
        }
        if (*p == '\0' || *p == '#') {
            continue;
        }

        /* "number = key", the "=" being optional */
        sym = (int) strtol(p, &q, 10);
        if (q == p) {
            sym = -1;
        }
        p = q;
        while (isspace((unsigned char) *p)) {
            p++;
        }
        if (*p == '=') {
            p++;
        }
        while (isspace((unsigned char) *p)) {
            p++;
        }
        k = 0;
        while (*p && !isspace((unsigned char) *p) &&
            k < (int) sizeof(key) - 1) {
            key[k++] = *p++;
        }
        key[k] = '\0';

        shape = shape_by_key(key);
        if (sym < FIRST_MAPPED_SYM || sym > LAST_MAPPED_SYM) {
            sprintf(msg, "%s, line %d: symbol numbers go from %d to %d",
                fn, lineno, FIRST_MAPPED_SYM, LAST_MAPPED_SYM);
            errmsg(msg);
            retval = RETURN_FAILURE;
        } else if (!is_mappable_shape(shape)) {
            sprintf(msg, "%s, line %d: %s symbol shape \"%s\"",
                fn, lineno, shape < 0 ? "unknown":"invalid", key);
            errmsg(msg);
            retval = RETURN_FAILURE;
        } else {
            sym_shapes[sym] = shape;
        }
    }
    fclose(fp);

    return retval;
}

/* create the directories leading to fn */
static void make_parent_dirs(char *fn)
{
    char *p;

    for (p = fn + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            mkdir(fn, 0755);
            *p = '/';
        }
    }
}

int save_symbol_map(void)
{
    char *fn, msg[GR_MAXPATHLEN + 128];
    FILE *fp;
    int i;

    if ((fn = symbol_map_file()) == NULL) {
        errmsg("No file to save the symbol shapes to (HOME or GRACE_SYMBOLS not set)");
        return RETURN_FAILURE;
    }

    make_parent_dirs(fn);
    if ((fp = fopen(fn, "w")) == NULL) {
        sprintf(msg, "Can't write %s: %s", fn, strerror(errno));
        errmsg(msg);
        return RETURN_FAILURE;
    }

    fprintf(fp, "# regrace symbol shapes: symbol number = shape\n");
    fprintf(fp, "# shapes:");
    for (i = 0; i < NUMBER_OF_SHAPES; i++) {
        if (is_mappable_shape(i)) {
            fprintf(fp, " %s", shapes[i].key);
        }
    }
    fprintf(fp, "\n");
    for (i = FIRST_MAPPED_SYM; i <= LAST_MAPPED_SYM; i++) {
        fprintf(fp, "%d = %s\n", i, shapes[sym_shapes[i]].key);
    }

    if (fclose(fp) != 0) {
        sprintf(msg, "Can't write %s: %s", fn, strerror(errno));
        errmsg(msg);
        return RETURN_FAILURE;
    }
    return RETURN_SUCCESS;
}
