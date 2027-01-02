/* HighStakesGB_FocusCam__FP4VEC3 -- 52 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Copies the focus vector into a global record and stores a constant into a second global.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01A140.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern VEC3 D_L15_0039BB78;
extern float D_L15_00259868;

void HighStakesGB_FocusCam__FP4VEC3(VEC3 *v)
{
    D_L15_0039BB78.x = v->x;
    D_L15_0039BB78.y = v->y;
    D_L15_0039BB78.z = v->z;
    D_L15_00259868 = 6.0f;
}
