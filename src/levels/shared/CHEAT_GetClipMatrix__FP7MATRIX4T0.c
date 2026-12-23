/* CHEAT_GetClipMatrix__FP7MATRIX4T0 -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the projection and clip matrices, mirrored when the mirror cheat is
 * active.
 */

typedef struct { float m[4][4]; } MATRIX4;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern const MATRIX4 *DISPLAY_GetProjectionMatrix__Fv(void);
extern const MATRIX4 *DISPLAY_GetClipMatrix__Fv(void);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern const MATRIX4 D_L01_002933D8;

void CHEAT_GetClipMatrix__FP7MATRIX4T0(MATRIX4 *projection, MATRIX4 *clip)
{
    if (CHEAT_IsActive__FUi(3)) {
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(projection, DISPLAY_GetProjectionMatrix__Fv(), &D_L01_002933D8);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(clip, DISPLAY_GetClipMatrix__Fv(), &D_L01_002933D8);
    } else {
        *projection = *DISPLAY_GetProjectionMatrix__Fv();
        *clip = *DISPLAY_GetClipMatrix__Fv();
    }
}
