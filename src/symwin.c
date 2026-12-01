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
 * Symbol shapes: choose the shape drawn for each symbol number. Written
 * on the toolkit-neutral API of motifinc.h.
 *
 */

#include <config.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "defines.h"
#include "globals.h"
#include "utils.h"
#include "draw.h"
#include "symbols.h"
#include "motifinc.h"
#include "protos.h"

#define NMAPPED (LAST_MAPPED_SYM - FIRST_MAPPED_SYM + 1)

typedef struct {
    Widget top;
    OptionStructure *shape[NMAPPED];
    Widget file;
} SymbolsUI;

static SymbolsUI sui;

static void show_symbol_shapes(void)
{
    char *fn = symbol_map_file();
    char buf[GR_MAXPATHLEN + 32];
    int i;

    for (i = 0; i < NMAPPED; i++) {
        SetOptionChoice(sui.shape[i], symbol_shape(FIRST_MAPPED_SYM + i));
    }
    sprintf(buf, "Saved in: %s", fn ? fn:"(nowhere: GRACE_SYMBOLS is empty)");
    SetLabel(sui.file, buf);
}

/* Apply/Accept: use the shapes chosen and save them */
static int symbols_aac_cb(void *data)
{
    int i;

    for (i = 0; i < NMAPPED; i++) {
        set_symbol_shape(FIRST_MAPPED_SYM + i, GetOptionChoice(sui.shape[i]));
    }
    update_setapp_symbol_names();
    xdrawgraph();

    return save_symbol_map();
}

/* show the usual shapes; they are used on Apply */
static void defaults_cb(void *data)
{
    int i;

    for (i = 0; i < NMAPPED; i++) {
        SetOptionChoice(sui.shape[i], FIRST_MAPPED_SYM + i);
    }
}

void create_symbols_frame(void *data)
{
    set_wait_cursor();

    if (sui.top == NULL) {
        Widget panel, fr, rc, button;
        OptionItem items[NUMBER_OF_SHAPES];
        char label[16];
        int i, n;

        sui.top = CreateDialogForm(app_shell, "Symbol shapes");
        panel = CreateVContainer(sui.top);

        n = 0;
        for (i = 0; i < NUMBER_OF_SHAPES; i++) {
            if (is_mappable_shape(i)) {
                items[n].value = i;
                items[n].label = shape_name(i);
                n++;
            }
        }

        fr = CreateFrame(panel, "Shape of each symbol number");
        rc = CreateVContainer(fr);
        for (i = 0; i < NMAPPED; i++) {
            sprintf(label, "%2d:", FIRST_MAPPED_SYM + i);
            sui.shape[i] = CreateOptionChoice(rc, label, 0, n, items);
        }
        button = CreateButton(rc, "Usual shapes");
        AddButtonCB(button, defaults_cb, NULL);

        CreateLabel(panel,
            "Projects store symbol numbers, not shapes: they are drawn\n"
            "with these shapes by xmgrace, gracebat and grace on this\n"
            "account, and with the usual ones elsewhere.");
        sui.file = CreateLabel(panel, "Saved in:");

        CreateAACDialog(sui.top, panel, symbols_aac_cb, NULL);
    }
    show_symbol_shapes();

    RaiseWindow(GetParent(sui.top));
    unset_wait_cursor();
}
