/* func_L03_136BE8 -- 196 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resets a search state block, runs a closest-point probe on the path held by
 * the object, then stores the probe results when the probe succeeds.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0589C0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    int x;
    int y;
    int z;
} IVEC3;

typedef struct State {
    char pad_00[0x30];
    VEC3 pos;                 /* 0x30 */
    char pad_3C[0xCFC - 0x3C];
    int idx_CFC;              /* 0xCFC */
    float val_D00;            /* 0xD00 */
    float f_D04;              /* 0xD04 */
    float f_D08;              /* 0xD08 */
    IVEC3 z_D0C;              /* 0xD0C */
    char pad_D18[0xD2C - 0xD18];
    float c_D2C;              /* 0xD2C */
    float c_D30;              /* 0xD30 */
    char pad_D34[4];
    int e_D38;                /* 0xD38 */
    char pad_D3C[0xD48 - 0xD3C];
    int z_D48;                /* 0xD48 */
} State;

extern int GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(void *out, void *curve, void *pt,
                                                                        int *idx, float *val,
                                                                        const void *normal,
                                                                        const float *distance_sq);
extern float func_L03_135238(void *object, int index, float f);

static __inline__ void Zero3(IVEC3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

void func_L03_136BE8(State *state, void *object)
{
    char scratch[16];
    int index;
    float value;
    float result;

    state->e_D38 = 8;
    state->c_D2C = 2.0f * (1.0f / 25.0f);
    state->c_D30 = 5.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
    state->z_D48 = 0;
    Zero3(&state->z_D0C);
    value = state->val_D00;
    index = state->idx_CFC;
    if (GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(scratch, object, &state->pos,
                                                                     &index, &value, 0, 0)) {
        result = func_L03_135238(object, index, 0.0f);
        state->val_D00 = value;
        state->idx_CFC = index;
        state->f_D04 = result;
        state->f_D08 = result + value;
    }
}
