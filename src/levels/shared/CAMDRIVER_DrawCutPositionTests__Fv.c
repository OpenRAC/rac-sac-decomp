/* CAMDRIVER_DrawCutPositionTests__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the last cut position test of the camera: the line and the two spheres.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern VEC3 D_L01_0031A5C0;
extern VEC3 D_L01_0031A5D0;
extern VEC3 D_L01_0031A5E0;
extern VEC3 D_L01_0031A5F0;
extern float D_L01_0031A5FC;
extern float D_L01_0031A600;

extern void DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(const VEC3 *from, const VEC3 *to,
    unsigned int color, int unk_3);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int color);

void CAMDRIVER_DrawCutPositionTests__Fv(void)
{
    DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(&D_L01_0031A5C0, &D_L01_0031A5D0, 0xFF00FF00, 0);
    DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&D_L01_0031A5E0, D_L01_0031A5FC, 0xFFFF0000);
    DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&D_L01_0031A5F0, D_L01_0031A600, 0xFFFF0000);
}
