/* func_L01_116778 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the pending flag is set, registers the stage render callback with the
 * given argument, on layer 9 in level 29 and on layer 13 elsewhere, and clears
 * the flag. The callback is a no-op stub placed directly after this function.
 */

extern unsigned char D_L01_0026CBAC;
extern int G_levelId;
extern void D_L01_001167D0(int layer, void *arg);

extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);

void func_L01_116778(void *arg)
{
    if (D_L01_0026CBAC != 0) {
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(G_levelId == 29 ? 9 : 13, D_L01_001167D0, arg);
        D_L01_0026CBAC = 0;
    }
}

void D_L01_001167D0(int layer, void *arg)
{
}
