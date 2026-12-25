/* SCRNMAP_CenterMapAround__Fss -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scrolls the map screen so that the given map position lands in the middle of
 * the view, then keeps the scroll offset within its limits.
 */

extern void SCRNMAP_TransformMapToView__FffPsT2(float mapX, float mapY, short *x, short *y);
extern void SCRNMAP_ClampMapOffset__FPiT0(int *x, int *y);
extern float g_ZoomFactor;
extern int D_L01_0026306C;      /* horizontal map offset */
extern int D_L01_00263070;      /* vertical map offset */

void SCRNMAP_CenterMapAround__Fss(short mapX, short mapY)
{
    short x = mapX;
    short y = mapY;

    SCRNMAP_TransformMapToView__FffPsT2(x, y, &x, &y);
    D_L01_0026306C += (int)((240 - x) / g_ZoomFactor);
    D_L01_00263070 += (int)((136 - y) / g_ZoomFactor);
    SCRNMAP_ClampMapOffset__FPiT0(&D_L01_0026306C, &D_L01_00263070);
}
