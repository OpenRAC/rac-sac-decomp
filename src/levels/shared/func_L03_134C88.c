/* func_L03_134C88 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_056B20.c (commit 3470a58cb).
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern VEC3 D_L03_002D8B68;
extern float D_L03_002D8B90[];
extern float D_L03_003DDDD0;
extern float D_L03_003DDDD8[];

extern float sqrtf(float);
extern float expf(float);

void func_L03_134C88(void)
{
    int i;

    D_L03_003DDDD0 = sqrtf(D_L03_002D8B68.x * D_L03_002D8B68.x
                       + D_L03_002D8B68.y * D_L03_002D8B68.y
                       + D_L03_002D8B68.z * D_L03_002D8B68.z);
    for (i = 0; i < 5; i++) {
        D_L03_003DDDD8[i] = expf(-D_L03_002D8B90[i]);
    }
}
