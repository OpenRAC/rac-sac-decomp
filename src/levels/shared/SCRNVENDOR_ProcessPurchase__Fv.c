/* SCRNVENDOR_ProcessPurchase__Fv -- 912 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the price of the selected vendor item from the player and hands the
 * item over: ammo, a weapon mod, a titan upgrade or a new gadget.  The menu
 * is then rebuilt with the same entry selected.
 */
typedef struct tICONMENU_NODE {
    char pad_00[0xC];
    int kind;                   /* 0x0C */
    unsigned int gadget;        /* 0x10 */
    unsigned int mod;           /* 0x14 */
} tICONMENU_NODE;

typedef struct tICONMENU {
    char pad_00[0xC];
    unsigned int current;       /* 0x0C */
    char pad_10[0x48];
} tICONMENU;

typedef struct GlobalVars {
    char pad_000[0xEC8];
    unsigned int bolts;         /* 0xEC8 */
    char pad_ECC[0xC];
    unsigned int specialMove;   /* 0xED8 */
} GlobalVars;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
    unsigned int ammo;          /* 0x60 */
} GadgetData;

typedef struct ItemDef {
    char pad_00[0x40];
    unsigned int maxAmmo;       /* 0x40 */
} ItemDef;

extern tICONMENU D_L01_003A98F8;
extern GlobalVars *pGV;
extern unsigned int D_L01_00265E50;
extern int D_L01_00265E54;
extern int D_L01_00265E48;
extern unsigned char D_L01_00265E59;
extern unsigned char D_L01_00265E5B;
extern int G_levelId;
extern unsigned int g_GameToPauseData;
extern const char D_L01_002A0808[];

extern tICONMENU_NODE *ICONMENU_GetCurrentItemNode__FP9tICONMENU(tICONMENU *menu);
extern int ICONMENU_SetCurrentSelectedItem__FP9tICONMENUUi(tICONMENU *menu, unsigned int index);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern void GADGET_ResetAllWeaponAmmoToRespectiveMax__Fb(int reset_special);
extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int gadget, unsigned int mod, unsigned int slot);
extern int GADGET_InstallMod__FUiUi(unsigned int gadget, unsigned int mod);
extern int GADGET_SetPowerLevel__FUiUib(unsigned int gadget, unsigned int level, int refill);
struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsItem__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int notify);
extern int GADGET_IsGadgetOfCharAndOfType__F8PLR_TYPE7eGADGET12eGADGET_TYPE(int character, unsigned int gadget, int type);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int flag, unsigned short value, unsigned char bit);
extern void LEVEL_SetSpecialMoveSellability__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void func_L01_0A8E48(void);

void SCRNVENDOR_ProcessPurchase__Fv(void)
{
    tICONMENU_NODE *node = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);
    unsigned int current;

    pGV->bolts -= D_L01_00265E50;
    D_L01_00265E50 = 0;
    D_L01_00265E59 = 1;
    current = D_L01_003A98F8.current;

    if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
        GadgetData *data = GADGET_GetData__FUi(10);
        unsigned int ammo = data->ammo;

        GADGET_ResetAllWeaponAmmoToRespectiveMax__Fb(0);
        func_L01_0A8E48();
        data->ammo = ammo;
    } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
        GadgetData *data = GADGET_GetData__FUi(node->gadget);
        ItemDef *def = GADGET_GetDataDef__FUi(node->gadget);

        data->ammo += D_L01_00265E54;
        if (data->ammo > def->maxAmmo)
            data->ammo = def->maxAmmo;
        func_L01_0A8E48();
    } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
        unsigned int slot;

        for (slot = 0; slot < 3; slot++) {
            if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(node->gadget, node->mod, slot)) {
                GADGET_InstallMod__FUiUi(node->gadget, node->mod);
                break;
            }
        }
        func_L01_0A8E48();
    } else if (SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(node)) {
        GadgetData *data = GADGET_GetData__FUi(node->gadget);

        GADGET_GetDataDef__FUi(node->gadget);
        GADGET_SetPowerLevel__FUiUib(node->gadget, data->level + 1, 1);
        if (!GADGET_IsItem__FUi(node->gadget)) {
            if (G_levelId == 3 || G_levelId == 9 || G_levelId == 21 || G_levelId == 25)
                g_GameToPauseData = node->gadget;
        }
        func_L01_0A8E48();
    } else {
        GADGET_GetData__FUi(node->gadget);
        GADGET_GetDataDef__FUi(node->gadget);
        GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(node->gadget, 1, 1);
        if (node->gadget == 0x26)
            HUDHELP_showHelp__FPCciUibT3(D_L01_002A0808, -0x20, 0xFFFFFFFF, 1, 0);
        if (!GADGET_IsItem__FUi(node->gadget) && node->gadget != 0x1A && node->gadget != 0x17 && node->gadget == 10) {
            if (G_levelId == 3 || G_levelId == 9 || G_levelId == 21 || G_levelId == 25)
                g_GameToPauseData = node->gadget;
        }
        if (GADGET_IsGadgetOfCharAndOfType__F8PLR_TYPE7eGADGET12eGADGET_TYPE(0, node->gadget, 2)) {
            if (pGV->specialMove != 0) {
                int bit = 0;

                switch (pGV->specialMove) {
                case 4:
                    bit = 0;
                    break;
                case 2:
                    bit = 1;
                    break;
                case 9:
                    bit = 2;
                    break;
                case 7:
                    bit = 3;
                    break;
                case 8:
                    bit = 4;
                    break;
                case 10:
                    bit = 5;
                    break;
                case 5:
                    bit = 7;
                    break;
                }
                GLOBAL_SetFlagBitU16__FUiUsUc(0x16, 1, bit);
                GLOBAL_SetFlagBitU16__FUiUsUc(0x94, 1, bit);
            }
            pGV->specialMove = node->gadget;
        }
        LEVEL_SetSpecialMoveSellability__Fv();
        func_L01_0A8E48();
    }

    HUDSOUND_Play__F9eHUDSOUND(13);
    D_L01_00265E48 = 4;
    ICONMENU_SetCurrentSelectedItem__FP9tICONMENUUi(&D_L01_003A98F8, current);
    D_L01_00265E5B = 1;
}
