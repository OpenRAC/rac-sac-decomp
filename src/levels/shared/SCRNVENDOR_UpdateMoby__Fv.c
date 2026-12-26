/* SCRNVENDOR_UpdateMoby__Fv -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the model that the vendor screen shows for the selected menu entry: one for full
 * ammunition, for ammunition, for a weapon upgrade or for a gadget. Clears the shown form when
 * that model is not found, and keeps the gadget as the one shown last.
 * A test looks whether the entry is for another gadget than the one shown last; nothing reads its
 * result. The compiler removed the test. In the retail code only the upper half of the address of
 * the gadget shown last is left of it: it is formed early and kept in a saved register up to the
 * store at the end.
 * The gadget data asked for before the last three cases are not read either; that call is in the
 * retail code.
 */

typedef struct tICONMENU tICONMENU;

typedef struct tICONMENU_NODE {
    char pad_00[0x10];
    unsigned int gadget;                /* 0x10 */
    unsigned int mod;                   /* 0x14 */
} tICONMENU_NODE;

typedef struct GadgetDataDef {
    char pad_00[0x48];
    unsigned int ammoForm;              /* 0x48 */
} GadgetDataDef;

typedef struct GadgetModDef {
    unsigned int type;                  /* 0x00 */
    unsigned int form;                  /* 0x04 */
} GadgetModDef;

typedef struct MobyForm MobyForm;

extern unsigned int D_L01_00266F74;
extern unsigned int D_L01_00266F78;
extern unsigned char D_L01_00266F7C;
extern unsigned int D_L01_00265E68;
extern unsigned int D_L01_00265788[];
extern MobyForm *D_L01_003A99F8;
extern tICONMENU D_L01_003A98F8;
extern const char D_L01_002A0888[];
extern tICONMENU_NODE *ICONMENU_GetCurrentItemNode__FP9tICONMENU(tICONMENU *menu);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern GadgetDataDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern GadgetModDef *GADGET_GetModDef__FUi(unsigned int mod);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);
extern int SCRNVENDOR_InitMoby__FUiUi(unsigned int typeId, unsigned int formId);

/* The type and the form of the model for a menu entry. */
static __inline__ void ChooseMoby(const tICONMENU_NODE *node, unsigned int gadget, unsigned int *type, unsigned int *form)
{
    if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
        D_L01_00266F7C = 1;
        *type = 0x0B3B7040;
        *form = 0x13AF245F;
    } else {
        GADGET_GetDataDef__FUi(gadget);
        if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
            GadgetDataDef *def = GADGET_GetDataDef__FUi(gadget);

            if (gadget == 18) {
                D_L01_00266F7C = 0;
                *form = *type = 0x940D598D;
            } else {
                D_L01_00266F7C = 1;
                *type = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A0888);
                *form = def->ammoForm;
            }
        } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
            GadgetModDef *mod = GADGET_GetModDef__FUi(node->mod);

            *type = mod->type;
            *form = mod->form;
            D_L01_00266F7C = 0;
        } else {
            *type = 0x19E8957C;
            *form = D_L01_00265788[gadget];
            D_L01_00266F7C = 0;
        }
    }
}

void SCRNVENDOR_UpdateMoby__Fv(void)
{
    tICONMENU_NODE *node;
    unsigned int gadget;
    int changed;

    D_L01_00266F74 = 0;
    D_L01_00266F78 = 0;
    node = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);
    if (node == 0)
        return;
    changed = D_L01_00265E68 == 0xFFFFFFFF || node->gadget != D_L01_00265E68;
    gadget = node->gadget;
    ChooseMoby(node, gadget, &D_L01_00266F74, &D_L01_00266F78);
    if (!SCRNVENDOR_InitMoby__FUiUi(D_L01_00266F74, D_L01_00266F78))
        D_L01_003A99F8 = 0;
    D_L01_00265E68 = gadget;
}
