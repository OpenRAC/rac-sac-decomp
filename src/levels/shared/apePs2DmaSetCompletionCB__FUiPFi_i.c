/* apePs2DmaSetCompletionCB__FUiPFi_i -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the function called when a DMA transfer completes, or removes the current
 * one when there is no function.
 */

extern int D_FE_0010A514;
extern int AddDmacHandler(int channel, int (*handler)(int), int next);
extern int EnableDmac(int channel);
extern int RemoveDmacHandler(int channel, int handlerId);
extern int DisableDmac(int channel);

void apePs2DmaSetCompletionCB__FUiPFi_i(unsigned int channel, int (*handler)(int))
{
    int dmac = 0;

    switch (channel) {
    case 1:
        dmac = 1;
        break;
    case 2:
        dmac = 2;
        break;
    }
    if (handler != 0) {
        D_FE_0010A514 = AddDmacHandler(dmac, handler, 0);
        EnableDmac(dmac);
    } else if (D_FE_0010A514 >= 0) {
        RemoveDmacHandler(dmac, D_FE_0010A514);
        DisableDmac(dmac);
        D_FE_0010A514 = -1;
    }
}
