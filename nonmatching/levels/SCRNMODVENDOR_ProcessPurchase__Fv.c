/* SCRNMODVENDOR_ProcessPurchase__Fv -- 176 bytes. LEVEL1.REL 0x0AA5D0 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias:: { int *b = &pGV->bolts; *b = *b -
 * D_L01_00266F8C; }. Without it: first difference at body byte 0x44: pGV
 * and D_L01_002670A4 lui/load order, retail loads pGV before the 0x2670A4
 * store.
 *
 * Looks up the selected vendor node, charges the stored price, installs the
 * mod when it has a definition, then refreshes the weapon mesh group.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D19B8.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    char pad_00[0x24];
    unsigned int gadget;            /* 0x24 */
} VendorNode;

typedef struct {
    char pad_00[0xEC8];
    int bolts;                      /* 0xEC8 */
} VendorGV;

extern char D_L01_003A9A48[];
extern int D_L01_00266F8C;
extern char D_L01_00266F91;
extern int D_L01_002670A4;
extern VendorGV *pGV;
extern struct PLAYER *g_pActivePlayer;

extern VendorNode *ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(char *menu);
extern void *GADGET_GetData__FUi(unsigned int id);
extern void *GADGET_GetDataDef__FUi(unsigned int id);
extern unsigned int func_L01_0AA390(void);
extern void *GADGET_GetModDef__FUi(unsigned int id);
extern int GADGET_InstallMod__FUiUi(unsigned int slot, unsigned int mod);
extern void WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(struct PLAYER *p, unsigned int idx);
extern void func_L01_0AAF88(void);

void SCRNMODVENDOR_ProcessPurchase__Fv(void)
{
    VendorNode *node;
    unsigned int mod;
    void *def;

    node = ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(D_L01_003A9A48);
    GADGET_GetData__FUi(node->gadget);
    GADGET_GetDataDef__FUi(node->gadget);
    mod = func_L01_0AA390();
    def = GADGET_GetModDef__FUi(mod);
    D_L01_002670A4 = 0;
    {
        int *b = &pGV->bolts;
        *b = *b - D_L01_00266F8C;
    }
    D_L01_00266F91 = 1;
    if (def != 0) {
        GADGET_InstallMod__FUiUi(node->gadget, mod);
        WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(g_pActivePlayer, node->gadget);
        func_L01_0AAF88();
    }
}
