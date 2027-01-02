/* SCRNVENDOR_UpdateStateBuying__Fv -- 1000 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the buying state of the vendor screen: lets the player choose how much
 * ammo to buy, or asks for confirmation of a mod, titan or gadget purchase.
 */
typedef struct tICONMENU_NODE {
    char pad_00[0xC];
    int kind;                   /* 0x0C */
    unsigned int gadget;        /* 0x10 */
    unsigned int mod;           /* 0x14: mod id, or the most ammo that can be bought */
} tICONMENU_NODE;

typedef struct tICONMENU {
    char pad_00[0x58];
} tICONMENU;

typedef struct ItemDef {
    char pad_00[0x10];
    int nameId;                 /* 0x10 */
    char pad_14[0x28];
    unsigned int ammoPrice;     /* 0x3C */
} ItemDef;

typedef struct PLAYER PLAYER;

extern tICONMENU D_L01_003A98F8;
extern int D_L01_00265E48;
extern unsigned int D_L01_00265E50;
extern int D_L01_00265E54;
extern char D_L01_00265E70[];
extern PLAYER *g_pActivePlayer;

extern tICONMENU_NODE *ICONMENU_GetCurrentItemNode__FP9tICONMENU(tICONMENU *menu);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(tICONMENU_NODE *node);
extern int SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(tICONMENU_NODE *node);
extern void SCRNVENDOR_ProcessPurchase__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern unsigned char *GADGET_GetData__FUi(unsigned int gadget);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, const char *a, const char *b, const char *c);
extern unsigned int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);

void SCRNVENDOR_UpdateStateBuying__Fv(void)
{
    tICONMENU_NODE *node = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);

    if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
        HUDSOUND_Play__F9eHUDSOUND(8);
        SCRNVENDOR_ProcessPurchase__Fv();
        D_L01_00265E48 = 4;
    } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
        unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
        tICONMENU_NODE *item = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);

        if (item != 0) {
            ItemDef *def = GADGET_GetDataDef__FUi(item->gadget);
            unsigned char *data = GADGET_GetData__FUi(item->gadget);

            if (def != 0 && data != 0) {
                float price = def->ammoPrice;

                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 16)
                    price *= 10.0f;

                if (buttons & 1) {
                    if (D_L01_00265E54 > 0) {
                        HUDSOUND_Play__F9eHUDSOUND(8);
                        D_L01_00265E54--;
                    }
                } else if (buttons & 2) {
                    if (D_L01_00265E54 < item->mod) {
                        HUDSOUND_Play__F9eHUDSOUND(8);
                        D_L01_00265E54++;
                    }
                } else if (buttons & 4) {
                    if (D_L01_00265E54 != item->mod) {
                        HUDSOUND_Play__F9eHUDSOUND(8);
                        D_L01_00265E54 += 10;
                    }
                } else if (buttons & 8) {
                    if (D_L01_00265E54 != 0) {
                        HUDSOUND_Play__F9eHUDSOUND(8);
                        D_L01_00265E54 -= 10;
                    }
                } else if (buttons & 0x10) {
                    D_L01_00265E48 = 4;
                    HUDSOUND_Play__F9eHUDSOUND(0);
                    return;
                }

                if (D_L01_00265E54 > (int)item->mod)
                    D_L01_00265E54 = item->mod;
                if (D_L01_00265E54 < 0)
                    D_L01_00265E54 = 0;
                D_L01_00265E50 = (unsigned int)(D_L01_00265E54 * price);

                if (buttons & 0x80) {
                    HUDSOUND_Play__F9eHUDSOUND(1);
                    SCRNVENDOR_ProcessPurchase__Fv();
                }
            }
        }
    } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
        ItemDef *def = GADGET_GetModDef__FUi(node->mod);

        sprintf(D_L01_00265E70, GetStr__Fi(0x704), GetStr__Fi(def->nameId));
        HUDDIAG_Show__FUiPcN21(3, D_L01_00265E70, GetStr__Fi(0x71B), GetStr__Fi(0x71D));
        switch (HUDDIAG_GetLastInput__Fv()) {
        case 0:
            break;
        case 1:
            HUDDIAG_Terminate__Fb(0);
            SCRNVENDOR_ProcessPurchase__Fv();
            break;
        case 2:
            HUDDIAG_Terminate__Fb(0);
            D_L01_00265E48 = 4;
            break;
        }
    } else {
        tICONMENU_NODE *item = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);
        unsigned int input;

        if (item != 0) {
            char name[256];
            unsigned int level = SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(item) ? 4 : 0;

            WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(g_pActivePlayer, name, item->gadget, level, 0, 255);
            sprintf(D_L01_00265E70, GetStr__Fi(0x704), name);
            HUDDIAG_Show__FUiPcN21(3, D_L01_00265E70, GetStr__Fi(0x71B), GetStr__Fi(0x71D));
        }
        input = HUDDIAG_GetLastInput__Fv();
        GADGET_GetData__FUi(item->gadget);
        GADGET_GetDataDef__FUi(item->gadget);
        switch (input) {
        case 0:
            break;
        case 1:
            HUDDIAG_Terminate__Fb(0);
            SCRNVENDOR_ProcessPurchase__Fv();
            break;
        case 2:
            HUDDIAG_Terminate__Fb(0);
            D_L01_00265E48 = 4;
            break;
        }
    }
}
