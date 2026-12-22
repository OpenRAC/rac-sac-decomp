/* SCRNMODVENDOR_ProcessPurchase__Fv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Buys the mod that is selected in the mod vendor: pays for it, installs it on its weapon
 * and shows the weapon with it.
 */

struct GADGET_Data;
struct GADGET_ModDef;
struct PLAYER;

typedef struct VendorItem {
    char pad_00[0x24];
    unsigned int gadget;            /* 0x24 */
} VendorItem;

typedef struct GlobalVars {
    char pad_000[0xEC8];
    int bolts;                      /* 0xEC8 */
} GlobalVars;

struct tICONHORMENU;

typedef struct VendorInt {
    int value;                      /* 0x00 */
} VendorInt;

typedef struct VendorFlag {
    char value;                     /* 0x00 */
} VendorFlag;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

typedef struct PlayerRef {
    struct PLAYER *player;          /* 0x00 */
} PlayerRef;

extern struct tICONHORMENU D_L01_003A9A48;
extern VendorInt D_L01_00266F8C;
extern VendorFlag D_L01_00266F91;
extern VendorInt D_L01_002670A4;
extern GlobalVarsRef pGV;
extern PlayerRef g_pActivePlayer;
extern VendorItem *ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(struct tICONHORMENU *menu);
extern struct GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern struct GADGET_Data *GADGET_GetDataDef__FUi(unsigned int gadget);
extern struct GADGET_ModDef *GADGET_GetModDef__FUi(unsigned int mod);
extern int GADGET_InstallMod__FUiUi(unsigned int gadget, unsigned int mod);

extern void WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(struct PLAYER *player,
                                                                      unsigned int gadget);

extern unsigned int func_L01_0AA390(void);
extern void func_L01_0AAF88(void);

void SCRNMODVENDOR_ProcessPurchase__Fv(void)
{
    VendorItem *item = ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(&D_L01_003A9A48);
    unsigned int mod;
    struct GADGET_ModDef *def;

    GADGET_GetData__FUi(item->gadget);
    GADGET_GetDataDef__FUi(item->gadget);
    mod = func_L01_0AA390();
    def = GADGET_GetModDef__FUi(mod);
    D_L01_002670A4.value = 0;
    pGV.vars->bolts -= D_L01_00266F8C.value;
    D_L01_00266F91.value = 1;
    if (def != 0) {
        GADGET_InstallMod__FUiUi(item->gadget, mod);
        WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(g_pActivePlayer.player,
                                                                  item->gadget);
        func_L01_0AAF88();
    }
}
