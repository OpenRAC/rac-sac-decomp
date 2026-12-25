/* GetCurrentItemNode__Fv -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the selected node of the vendor menu. The second function returns the
 * description of that item from the ammo, mod or weapon table, or the default one
 * when nothing fits. The weapon table is searched in the same way in two branches.
 */

typedef struct tICONMENU tICONMENU;

typedef struct tICONMENU_NODE {
    char pad_00[0xC];
    int kind;                       /* 0x0C */
    unsigned int gadget;            /* 0x10 */
    unsigned int mod;               /* 0x14 */
} tICONMENU_NODE;

typedef struct ModDef {
    int unk_00;                     /* 0x00 */
    unsigned int id;                /* 0x04 */
} ModDef;

typedef struct ItemInfo {
    unsigned int id;                /* 0x00 */
    char pad_04[0x1C];
} ItemInfo;                         /* size 0x20 */

extern tICONMENU D_L01_003A98F8;
extern ItemInfo D_L01_00265828;
extern ItemInfo D_L01_00265848[23];
extern ItemInfo D_L01_00265B28[8];
extern ItemInfo D_L01_00265C28[17];

extern tICONMENU_NODE *ICONMENU_GetCurrentItemNode__FP9tICONMENU(tICONMENU *menu);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern ModDef *GADGET_GetModDef__FUi(unsigned int mod);

tICONMENU_NODE *GetCurrentItemNode__Fv(void)
{
    return ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);
}

ItemInfo *func_L01_0A6ED0(void)
{
    tICONMENU_NODE *node = GetCurrentItemNode__Fv();

    if (node != 0) {
        if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
            unsigned int i;

            for (i = 0; i < 17; i++) {
                ItemInfo *info = &D_L01_00265C28[i];

                if (info->id == 0) {
                    return info;
                }
            }
        } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
            unsigned int i;

            for (i = 0; i < 17; i++) {
                ItemInfo *info = &D_L01_00265C28[i];

                if (info->id == node->gadget) {
                    return info;
                }
            }
        } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
            unsigned int i;

            for (i = 0; i < 8; i++) {
                ItemInfo *info = &D_L01_00265B28[i];

                if (info->id == GADGET_GetModDef__FUi(node->mod)->id) {
                    return info;
                }
            }
        } else if (SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(node)) {
            unsigned int i;

            for (i = 0; i < 23; i++) {
                ItemInfo *info = &D_L01_00265848[i];

                if (info->id == node->gadget) {
                    return info;
                }
            }
        } else {
            unsigned int i;

            for (i = 0; i < 23; i++) {
                if (D_L01_00265848[i].id == node->gadget) {
                    return &D_L01_00265848[i];
                }
            }
        }
    }
    return &D_L01_00265828;
}
