/* SCRNMAP_TransformMapToView__FffPsT2 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a point of the map picture into screen coordinates with the current zoom and
 * scroll position; the mirror cheat flips the result.
 * Both outputs first receive the untransformed coordinates and are then overwritten;
 * the retail code performs both pairs of stores.
 */

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern float g_ZoomFactor;
extern int D_L01_003A8EE8[10];
extern int D_L01_0026306C;
extern int D_L01_00263070;

void SCRNMAP_TransformMapToView__FffPsT2(float x, float y, short *outX, short *outY)
{
    int mirrored = CHEAT_IsActive__FUi(3);

    *outX = (short)x;
    *outY = (short)y;
    x = (x - 256.0f) * g_ZoomFactor + D_L01_003A8EE8[4];
    y = (y - 256.0f) * g_ZoomFactor + D_L01_003A8EE8[5];
    *outX = (short)(x + g_ZoomFactor * D_L01_0026306C);
    *outY = (short)(y + g_ZoomFactor * D_L01_00263070);
    if (mirrored) {
        *outX = 0x1E0 - *outX;
    }
}
