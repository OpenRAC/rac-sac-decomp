/* GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the stat block of each of the 40 gadgets into the global save table
 * that is written to the memory card.
 */

typedef struct GadgetStats {
    char pad0[0x5C];
    int v5C;
    int v60;
    int v64;
    unsigned char b68;
    unsigned char b69;
    unsigned char b6A;
    unsigned char b6B;
    unsigned char b6C;
    unsigned char b6D;
    char pad6E[2];
    int v70;
} GadgetStats;

extern GadgetStats *GADGET_GetData__FUi(unsigned int index);
extern char *pGV;

void GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv(void)
{
    unsigned int i;
    int off;
    GadgetStats *g;

    off = 0;
    i = 0;
    do {
        g = GADGET_GetData__FUi(i);
        i++;
        if (g) {
            *(int *)(pGV + off + 0xF0) = g->v60;
            *(int *)(pGV + off + 0xF4) = g->v64;
            *(int *)(pGV + off + 0xEC) = g->v5C;
            *(unsigned char *)(pGV + off + 0xF8) = g->b68;
            *(unsigned char *)(pGV + off + 0xFB) = g->b6B;
            *(unsigned char *)(pGV + off + 0xF9) = g->b69;
            *(unsigned char *)(pGV + off + 0xFC) = g->b6C;
            *(unsigned char *)(pGV + off + 0xFA) = g->b6A;
            *(unsigned char *)(pGV + off + 0xFD) = g->b6D;
            *(int *)(pGV + off + 0x100) = g->v70;
        }
        off += 0x18;
    } while (i < 40);
}
