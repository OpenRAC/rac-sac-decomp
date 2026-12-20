/* ClankPack_Update__FP4Mobyf -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the pulse phase held in the object's state block, folds it into
 * a triangle wave, and writes the resulting alpha-tinted colour word into
 * the object's colour field.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_0639E8.c.
 */

struct ClankPackState {
    char pad00[4];
    float phase;        /* 0x04 */
};

struct ClankPackObj {
    char pad00[0x58];
    struct ClankPackState *state;   /* 0x58 */
    char pad5C[0x6C - 0x5C];
    int color;          /* 0x6C */
};

void ClankPack_Update__FP4Mobyf(struct ClankPackObj *self, float delta)
{
    float *phase = &self->state->phase;
    int *color = &self->color;
    float adjusted;

    if (*phase < 1.0f)
        adjusted = *phase;
    else
        adjusted = 2.0f - *phase;
    *color = 0xff000000 | ((int)(adjusted * 88.0f + 112.0f) << 8);
    *phase = *phase + delta;
    if (*phase >= 2.0f)
        *phase = *phase - 2.0f;
}
