/* func_L01_0AAF88 -- 1000 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the icon menu of the gadget mod shop: every owned gadget with at least
 * one mod left to buy becomes an entry with the icons, names and prices of its
 * three slots. Two flags note whether a mod is on sale and whether the player
 * can afford one. The menu is then laid out from the HUD widgets.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D2408.c.
 */

typedef struct {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct {
    unsigned int values[3];
} ModNames;

typedef struct {
    char pad_00[0x20];
    unsigned int name;  /* 0x20 */
    unsigned int price; /* 0x24 */
    char pad_28[0x04];
    unsigned int label; /* 0x2C */
} ItemDef;

typedef struct {
    char pad_000[0x48];
    unsigned int gadgets[40];  /* 0x048 */
    unsigned int gadgetCount;  /* 0x0E8 */
    char pad_0EC[0xEC8 - 0xEC];
    unsigned int bolts;        /* 0xEC8 */
} GlobalVars;

typedef struct {
    char pad_00[0xDC];
} tICONHORMENU;

extern struct {
    GlobalVars *p;
} pGV;
extern void *D_L01_002670A0;
extern tICONHORMENU D_L01_003A9A48;
extern unsigned char D_L01_00266F90;
extern unsigned char D_L01_00266F92;
extern ModNames D_L01_002A0D58;

extern void *memset(void *dst, int value, unsigned int size);
extern int ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv(tICONHORMENU *menu, void *items);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int gadget, unsigned int mod, unsigned int slot);
extern int GADGET_IsModSellable__FUi(unsigned int mod);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern int ICONHORMENU_AddItem__FP12tICONHORMENUUiUiUiUiUiUiUiUiUiUiUiUiUiUiUi(
    tICONHORMENU *menu, unsigned int label, unsigned int icon0, unsigned int icon1, unsigned int icon2,
    unsigned int color, unsigned int name0, unsigned int name1, unsigned int name2, unsigned int gadget,
    unsigned int mod0, unsigned int mod1, unsigned int mod2, unsigned int price0, unsigned int price1,
    unsigned int price2);
extern int ICONHORMENU_EndAddingMenuItems__FP12tICONHORMENU(tICONHORMENU *menu);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void ICONHORMENU_SetIconPositionAndSizeBoxes__FP12tICONHORMENUP17HUD_BoundingBox16N81(
    tICONHORMENU *menu, HUD_BoundingBox16 *a, HUD_BoundingBox16 *b, HUD_BoundingBox16 *c, HUD_BoundingBox16 *d,
    HUD_BoundingBox16 *e, HUD_BoundingBox16 *f, HUD_BoundingBox16 *g, HUD_BoundingBox16 *h, HUD_BoundingBox16 *i);
extern void ICONHORMENU_SetIconScissorArea__FP12tICONHORMENUP17HUD_BoundingBox16(tICONHORMENU *menu, HUD_BoundingBox16 *box);
extern void ICONHORMENU_SetIconSpacing__FP12tICONHORMENUUiUi(tICONHORMENU *menu, unsigned int width, unsigned int margin);
extern void ICONHORMENU_SetIconScrollSpeed__FP12tICONHORMENUf(tICONHORMENU *menu, float speed);

void func_L01_0AAF88(void)
{
    unsigned int i;

    ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv(&D_L01_003A9A48, D_L01_002670A0);
    D_L01_00266F90 = 0;
    D_L01_00266F92 = 0;
    for (i = 0; i < pGV.p->gadgetCount; i++) {
        unsigned int gadget = pGV.p->gadgets[i];

        if (GADGET_PlayerHasGadget__FUi(gadget)) {
            char mods[3];
            unsigned int prices[3];
            ModNames names;
            int found = 0;

            memset(mods, 0, sizeof(mods));
            memset(prices, 0, sizeof(prices));
            names = D_L01_002A0D58;
            {
                unsigned int mod;

                for (mod = 0; mod < 31; mod++) {
                    unsigned int slot;

                    for (slot = 0; slot < 3; slot++) {
                        if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(gadget, mod, slot) && GADGET_IsModSellable__FUi(mod) &&
                            !GADGET_IsModInstalled__FUiUi(gadget, mod)) {
                            mods[slot] = mod;
                            prices[slot] = GADGET_GetModDef__FUi(mods[slot])->price;
                            names.values[slot] = GADGET_GetModDef__FUi(mods[slot])->name;
                            if (pGV.p->bolts >= prices[slot])
                                D_L01_00266F92 = 1;
                            D_L01_00266F90 = 1;
                            found = 1;
                        }
                    }
                }
            }
            if (found) {
                ICONHORMENU_AddItem__FP12tICONHORMENUUiUiUiUiUiUiUiUiUiUiUiUiUiUiUi(
                    &D_L01_003A9A48, GADGET_GetDataDef__FUi(gadget)->label, mods[0] ? 0x32 : 0, mods[1] ? 0x33 : 0,
                    mods[2] ? 0x56 : 0, 0xFFFFFFFF, names.values[0], names.values[1], names.values[2], gadget, mods[0],
                    mods[1], mods[2], prices[0], prices[1], prices[2]);
            }
        }
    }
    ICONHORMENU_EndAddingMenuItems__FP12tICONHORMENU(&D_L01_003A9A48);
    {
        HUD_BoundingBox16 a, b, c, d, e, f, g, h, k;

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BE, &a, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BF, &b, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C4, &c, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C5, &d, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C6, &e, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BB, &f, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C4, &g, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C5, &h, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C6, &k, 0.0f);
        ICONHORMENU_SetIconPositionAndSizeBoxes__FP12tICONHORMENUP17HUD_BoundingBox16N81(&D_L01_003A9A48, &a, &b, &c, &d, &e,
                                                                                        &f, &g, &h, &k);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C2, &a, 0.0f);
        ICONHORMENU_SetIconScissorArea__FP12tICONHORMENUP17HUD_BoundingBox16(&D_L01_003A9A48, &a);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BB, &a, 0.0f);
        ICONHORMENU_SetIconSpacing__FP12tICONHORMENUUiUi(&D_L01_003A9A48, GetWidth__17HUD_BoundingBox16(&a), 0x10);
        ICONHORMENU_SetIconScrollSpeed__FP12tICONHORMENUf(&D_L01_003A9A48, 8.0f);
    }
}
