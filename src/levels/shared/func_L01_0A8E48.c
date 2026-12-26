/* func_L01_0A8E48 -- 2032 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the vendor's icon menu: the ammunition the active character can
 * refill and the entry that refills everything, then the gadgets and mods
 * still for sale and, in replay mode, the upgraded weapons. Notes whether
 * anything is for sale and whether the player can pay for some of it, then
 * lays the menu out on screen.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x00 */
    int top;                    /* 0x04 */
    int right;                  /* 0x08 */
    int bottom;                 /* 0x0C */
} HUD_BoundingBox16;

typedef struct tICONMENU { int words[1]; } tICONMENU;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                  /* 0x5C */
    unsigned int ammo;          /* 0x60 */
} GadgetData;

typedef struct ItemDef {
    char pad_00[0x2C];
    unsigned int icon;          /* 0x2C */
    unsigned int price;         /* 0x30 */
    char pad_34[8];
    unsigned int ammoPrice;     /* 0x3C */
    unsigned int maxAmmo;       /* 0x40 */
} ItemDef;

typedef struct ModDef {
    char pad_00[0x1C];
    unsigned int icon;          /* 0x1C */
    int unk_20;
    unsigned int price;         /* 0x24 */
} ModDef;

typedef struct PlayerInfo {
    char pad_00[0x44];
    int character;              /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerInfo *info;           /* 0x574 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0xEC8];
    unsigned int bolts;         /* 0xEC8 */
} GlobalVars;

extern tICONMENU D_L01_003A98F8;
extern char D_L01_00265F70[];
extern unsigned char D_L01_00265E58;
extern unsigned char D_L01_00265E5A;
extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;

extern int GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(int character, unsigned int gadget);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern int GADGET_IsSellable__FUi(unsigned int gadget);
extern unsigned int GADGET_GetModId__FUiUi(unsigned int gadget, unsigned int slot);
extern int GADGET_IsModSellable__FUi(unsigned int mod);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern ModDef *GADGET_GetModDef__FUi(unsigned int mod);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int ICONMENU_BeginAddingMenuItems__FP9tICONMENUPvUi(tICONMENU *menu, void *items, unsigned int columns);
extern int ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(tICONMENU *menu, unsigned int icon, unsigned int group, unsigned int kind, unsigned int gadget, unsigned int value, unsigned int flags);
extern int ICONMENU_EndAddingMenuItems__FP9tICONMENU(tICONMENU *menu);
extern void ICONMENU_SetIconPositionAndSizeBoxes__FP9tICONMENUP17HUD_BoundingBox16T1(tICONMENU *menu, HUD_BoundingBox16 *first, HUD_BoundingBox16 *second);
extern void ICONMENU_SetIconScissorArea__FP9tICONMENUP17HUD_BoundingBox16(tICONMENU *menu, HUD_BoundingBox16 *box);
extern void ICONMENU_SetIconSpacing__FP9tICONMENUUi(tICONMENU *menu, unsigned int spacing);
extern void ICONMENU_SetIconScrollSpeed__FP9tICONMENUf(tICONMENU *menu, float speed);
extern void ICONMENU_SetNumberVisibleIconSlots__FP9tICONMENUUi(tICONMENU *menu, unsigned int count);

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return b < a ? b : a;
}

void func_L01_0A8E48(void)
{
    HUD_BoundingBox16 box;
    HUD_BoundingBox16 selectedBox;
    unsigned int total = 0;

    ICONMENU_BeginAddingMenuItems__FP9tICONMENUPvUi(&D_L01_003A98F8, D_L01_00265F70, 3);
    D_L01_00265E58 = 0;
    D_L01_00265E5A = 0;
    {
        unsigned int gadget;

        for (gadget = 0; gadget < 0x28; gadget++) {
            if (gadget != 0x11
                && GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(g_pActivePlayer->info->character, gadget)
                && GADGET_PlayerHasGadget__FUi(gadget)
                && !GADGET_PlayerHasButItIsHidden__FUi(gadget)
                && gadget != 0) {
                GadgetData *data = GADGET_GetData__FUi(gadget);
                ItemDef *def = GADGET_GetDataDef__FUi(gadget);

                if (data != 0 && def != 0 && data->ammo != def->maxAmmo && gadget != 10) {
                    unsigned int missing = 0;
                    unsigned int count;
                    float price;

                    if (data->ammo < def->maxAmmo) {
                        missing = def->maxAmmo;
                        missing -= data->ammo;
                    }
                    price = def->ammoPrice;
                    if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
                        price *= 10.0f;
                    count = pGV->bolts / price;
                    count = Min(count, missing);
                    total += (unsigned int)(count * price);
                    if (count != 0)
                        ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, def->icon, 2, 1, gadget, count, 0);
                }
            }
        }
    }
    if (total != 0) {
        D_L01_00265E58 = 1;
        ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, 3, 2, 2, 0xFFFFFFFF, total, 0);
        if (total <= pGV->bolts)
            D_L01_00265E5A = 1;
    }
    if (g_pActivePlayer->info->character == 1) {
        {
            unsigned int gadget;

            for (gadget = 1; gadget < 0x13; gadget++) {
                if (gadget == 10 && !GLOBALVARS_IsInReplayMode__Fv())
                    continue;
                if (GADGET_IsSellable__FUi(gadget) && !GADGET_PlayerHasGadget__FUi(gadget)) {
                    ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, GADGET_GetDataDef__FUi(gadget)->icon, 0, 0, gadget, 0, 0);
                    D_L01_00265E58 = 1;
                    if (GADGET_GetDataDef__FUi(gadget)->price <= pGV->bolts)
                        D_L01_00265E5A = 1;
                }
                if (GADGET_PlayerHasGadget__FUi(gadget)) {
                    D_L01_00265E58 = 1;
                    {
                        unsigned int slot;

                        for (slot = 0; slot < 3; slot++) {
                            unsigned int mod = GADGET_GetModId__FUiUi(gadget, slot);

                            if (GADGET_IsModSellable__FUi(mod) && !GADGET_IsModInstalled__FUiUi(gadget, mod)) {
                                ModDef *def = GADGET_GetModDef__FUi(mod);

                                ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, def->icon, 0, 3, gadget, mod, 0);
                                if (def->price <= pGV->bolts)
                                    D_L01_00265E5A = 1;
                            }
                        }
                    }
                }
            }
        }
        {
            unsigned int gadget;

            for (gadget = 0x16; gadget < 0x1B; gadget++) {
                if (GADGET_IsSellable__FUi(gadget) && !GADGET_PlayerHasGadget__FUi(gadget)) {
                    ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, GADGET_GetDataDef__FUi(gadget)->icon, 0, 0, gadget, 0, 0);
                    D_L01_00265E58 = 1;
                    if (GADGET_GetDataDef__FUi(gadget)->price <= pGV->bolts)
                        D_L01_00265E5A = 1;
                }
            }
        }
        {
            unsigned int gadget;

            for (gadget = 0x1B; gadget < 0x28; gadget++) {
                GADGET_IsSellable__FUi(gadget);
                GADGET_PlayerHasGadget__FUi(gadget);
                if (GADGET_IsSellable__FUi(gadget) && !GADGET_PlayerHasGadget__FUi(gadget)) {
                    ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, GADGET_GetDataDef__FUi(gadget)->icon, 0, 0, gadget, 0, 0);
                    D_L01_00265E58 = 1;
                    if (GADGET_GetDataDef__FUi(gadget)->price <= pGV->bolts)
                        D_L01_00265E5A = 1;
                }
            }
        }
    } else if (g_pActivePlayer->info->character == 0) {
        {
            unsigned int gadget;

            for (gadget = 1; gadget < 0xB; gadget++) {
                if (GADGET_PlayerHasGadget__FUi(gadget)) {
                    {
                        unsigned int slot;

                        for (slot = 0; slot < 3; slot++) {
                            unsigned int mod = GADGET_GetModId__FUiUi(gadget, slot);

                            if (GADGET_IsModSellable__FUi(mod) && !GADGET_IsModInstalled__FUiUi(gadget, mod)) {
                                ModDef *def;

                                D_L01_00265E58 = 1;
                                def = GADGET_GetModDef__FUi(mod);
                                ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, def->icon, 0, 3, gadget, mod, 0);
                                if (def->price <= pGV->bolts)
                                    D_L01_00265E5A = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (GLOBALVARS_IsInReplayMode__Fv()) {
        {
            unsigned int gadget;

            for (gadget = 0xB; gadget < 0x12; gadget++) {
                if (GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(g_pActivePlayer->info->character, gadget)) {
                    GadgetData *data = GADGET_GetData__FUi(gadget);
                    ItemDef *def = GADGET_GetDataDef__FUi(gadget);

                    if (data->level == 3) {
                        ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, def->icon, 0, 4, gadget, 0, 0);
                        D_L01_00265E58 = 1;
                        if (def->price <= pGV->bolts)
                            D_L01_00265E5A = 1;
                    }
                }
            }
        }
        {
            unsigned int gadget;

            for (gadget = 1; gadget < 10; gadget++) {
                if (GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(0, gadget)) {
                    GadgetData *data = GADGET_GetData__FUi(gadget);
                    ItemDef *def = GADGET_GetDataDef__FUi(gadget);

                    if (data->level == 3) {
                        ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(&D_L01_003A98F8, def->icon, 0, 4, gadget, 0, 0);
                        D_L01_00265E58 = 1;
                        if (def->price <= pGV->bolts)
                            D_L01_00265E5A = 1;
                    }
                }
            }
        }
    }
    ICONMENU_EndAddingMenuItems__FP9tICONMENU(&D_L01_003A98F8);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x20E, &box, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x20D, &selectedBox, 0.0f);
    ICONMENU_SetIconPositionAndSizeBoxes__FP9tICONMENUP17HUD_BoundingBox16T1(&D_L01_003A98F8, &box, &selectedBox);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x213, &box, 0.0f);
    ICONMENU_SetIconScissorArea__FP9tICONMENUP17HUD_BoundingBox16(&D_L01_003A98F8, &box);
    ICONMENU_SetIconSpacing__FP9tICONMENUUi(&D_L01_003A98F8, 0x14);
    ICONMENU_SetIconScrollSpeed__FP9tICONMENUf(&D_L01_003A98F8, 8.0f);
    ICONMENU_SetNumberVisibleIconSlots__FP9tICONMENUUi(&D_L01_003A98F8, 3);
}
