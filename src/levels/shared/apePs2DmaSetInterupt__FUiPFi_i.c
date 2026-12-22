/* apePs2DmaSetInterupt__FUiPFi_i -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the function called when a DMA channel finishes, or removes the current one
 * when there is no function.
 */

extern int D_FE_0010A518;
extern int AddIntcHandler(int cause, int (*handler)(int), int next);
extern void EnableIntc(int cause);
extern int RemoveIntcHandler(int cause, int handlerId);
extern int DisableIntc(int cause);

void apePs2DmaSetInterupt__FUiPFi_i(unsigned int channel, int (*handler)(int))
{
    int cause = 5;

    if (channel != 1)
        cause = 0;
    if (handler != 0) {
        D_FE_0010A518 = AddIntcHandler(cause, handler, -1);
        EnableIntc(cause);
    } else if (D_FE_0010A518 >= 0) {
        RemoveIntcHandler(cause, D_FE_0010A518);
        DisableIntc(cause);
        D_FE_0010A518 = -1;
    }
}
