/* GLOBALVARS_TransferMemcardDataToGadgetData__Fv -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the saved stat block of each of the 40 memory card entries back into
 * the stat block of the matching gadget.
 */

extern char *GADGET_GetData__FUi(unsigned int index);
extern char *pGV;

void GLOBALVARS_TransferMemcardDataToGadgetData__Fv(void)
{
    unsigned int i;
    int off;
    char *g;

    off = 0;
    i = 0;
    do {
        g = GADGET_GetData__FUi(i);
        i++;
        if (g) {
            *(int *)(g + 0x60) = *(int *)(pGV + off + 0xF0);
            *(int *)(g + 0x64) = *(int *)(pGV + off + 0xF4);
            *(int *)(g + 0x5C) = *(int *)(pGV + off + 0xEC);
            *(unsigned char *)(g + 0x68) = *(unsigned char *)(pGV + off + 0xF8);
            *(unsigned char *)(g + 0x6B) = *(unsigned char *)(pGV + off + 0xFB);
            *(unsigned char *)(g + 0x69) = *(unsigned char *)(pGV + off + 0xF9);
            *(unsigned char *)(g + 0x6C) = *(unsigned char *)(pGV + off + 0xFC);
            *(unsigned char *)(g + 0x6A) = *(unsigned char *)(pGV + off + 0xFA);
            *(unsigned char *)(g + 0x6D) = *(unsigned char *)(pGV + off + 0xFD);
            *(int *)(g + 0x70) = *(int *)(pGV + off + 0x100);
        }
        off += 0x18;
    } while (i < 40);
}
