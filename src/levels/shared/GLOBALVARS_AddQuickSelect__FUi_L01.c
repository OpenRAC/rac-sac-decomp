/* GLOBALVARS_AddQuickSelect__FUi -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a gadget into the first free quick select slot of its character. If
 * every slot is taken, a help message is shown instead.
 */

typedef struct QuickSelect {
    unsigned int slots[8];          /* 0x00 */
    char pad_20[0x14];
} QuickSelect;

typedef struct GlobalVars {
    char pad_00[0x198DC];
    QuickSelect quickSelect[2];     /* 0x198DC */
} GlobalVars;

extern GlobalVars *pGV;
struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsItem__FUi(unsigned int gadget);
extern int GADGET_GetCharOfGadget__F7eGADGET(unsigned int gadget);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

int GLOBALVARS_AddQuickSelect__FUi(unsigned int gadget)
{
    unsigned int i;
    int slot;

    if (!GADGET_IsItem__FUi(gadget)) {
        for (i = 0; i < 8; i++) {
            if (pGV->quickSelect[GADGET_GetCharOfGadget__F7eGADGET(gadget)].slots[i] == gadget)
                return 0;
        }

        slot = -1;
        for (i = 0; i < 8; i++) {
            if (pGV->quickSelect[GADGET_GetCharOfGadget__F7eGADGET(gadget)].slots[i] == 0) {
                slot = i;
                break;
            }
        }

        if (slot >= 0) {
            pGV->quickSelect[GADGET_GetCharOfGadget__F7eGADGET(gadget)].slots[slot] = gadget;
            return 1;
        }
        HUDHELP_showHelp__FPCciUibT3(0, -3, 0xFFFFFFFF, 1, 0);
    }
    return 0;
}
