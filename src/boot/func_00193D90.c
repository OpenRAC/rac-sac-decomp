/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/sceSifExitCmd.c
 */

/* Disable the command DMA channel and remove its registered handler. */
extern int func_00191910(int channel);
extern int func_00190A90(int channel, int handler);
extern int dma_handler_slot;
extern int sif_dma_busy;

void func_00193D90(void) {
    func_00191910(5);
    func_00190A90(5, dma_handler_slot);
    sif_dma_busy = 0;
}
