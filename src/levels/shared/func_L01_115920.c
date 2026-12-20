/* func_L01_115920 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the pending flag is set, registers the stage render callback for
 * layer 13 with the given argument and clears the flag. The callback is a
 * no-op stub placed directly after this function.
 */

extern unsigned char D_L01_0026CB98;
extern void D_L01_00115960(void);

extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(void), void *arg);

void func_L01_115920(void *arg)
{
    if (D_L01_0026CB98 != 0) {
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(13, D_L01_00115960, arg);
        D_L01_0026CB98 = 0;
    }
}

void D_L01_00115960(void)
{
}
