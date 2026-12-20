/* func_L01_116778 -- 96 bytes. LEVEL1.REL 0x116778 (7 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 3 of 24 words differ.
 * The layer select is emitted the opposite way round from retail: the
 * attempt preloads 9 and uses a conditional move on zero, while retail
 * preloads 13, loads 9 into the other register and uses a conditional move
 * on non-zero. Mismatch class: conditional-move (if-conversion) polarity.
 *
 * When a pending flag is set, registers a stage render callback on layer 9
 * or 13 (chosen by the level id) with the given argument, then clears the
 * flag. The unit includes the empty callback stub placed right after it.
 *
 * Reopen with the layer chosen by a ternary whose arms are written the
 * other way round, or with the level id tested for equality against its
 * constant rather than through the xor; retail also uses the xor, so the
 * xor by itself is not the difference.
 */
extern unsigned char D_L01_0026CBAC;
extern int G_levelId;
extern void D_L01_001167D0(void);

extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(void), void *arg);

void func_L01_116778(void *arg)
{
    int layer;

    if (D_L01_0026CBAC != 0) {
        layer = 9;
        if (G_levelId ^ 0x1D) {
            layer = 13;
        }
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(layer, D_L01_001167D0, arg);
        D_L01_0026CBAC = 0;
    }
}

void D_L01_001167D0(void)
{
}
