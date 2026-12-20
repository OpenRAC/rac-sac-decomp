/* SCRNCHEATS_UpdateListData__Fv -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the cheats list: begins adding menu items, sets the screen limits,
 * boxes and separator colours, adds thirty entries from a table and flags the menu.
 *
 * Adapted from rac5-sm-decomp src/levels/frontend/FRONTEND_01B8E0.c.
 */

struct Obj {
    char pad_00[0x14];
    unsigned int flags_14;
};

struct Rect {
    short v[8];
};

struct Pair {
    unsigned int a;
    unsigned int b;
};

extern struct Obj D_FE_001BED70;
extern char D_FE_00105778[];
extern struct Rect D_FE_00120EC0;
extern struct Pair D_FE_00107780[];

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(void *o, void *src, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(void *o, int a, int b, int c, int d);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(void *o, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(void *o, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(void *o, int a, int b);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(void *o, unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, int f, unsigned int g, unsigned int h);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(void *o);

void SCRNCHEATS_UpdateListData__Fv(void)
{
    unsigned int i;
    struct Pair *p;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(&D_FE_001BED70, D_FE_00105778, 0x2000, 0);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_FE_001BED70, D_FE_00120EC0.v[0], D_FE_00120EC0.v[2], D_FE_00120EC0.v[4], D_FE_00120EC0.v[6]);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_FE_001BED70, 0xC4, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_FE_001BED70, 0x40602020, 0xFFB07050);
    p = D_FE_00107780;
    for (i = 0; i < 30; i++) {
        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_FE_001BED70, 1, 1);
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_FE_001BED70, p->a, p->b, 0, 0, 0, 1, 0, 0xFFFFFFFF);
        p++;
    }
    D_FE_001BED70.flags_14 |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_FE_001BED70);
}
