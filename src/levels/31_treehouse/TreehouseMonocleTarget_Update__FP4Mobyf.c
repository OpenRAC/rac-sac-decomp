/* TreehouseMonocleTarget_Update__FP4Mobyf -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pulses the red of the monocle target's colour with a triangle wave while
 * the target has its glowing form.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ClankPack_Update__FP4Mobyf.c.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct MonocleTargetState {
    char pad_00[0xC];
    float phase;                    /* 0x0C */
} MonocleTargetState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    MonocleTargetState *state;      /* 0x58 */
    char pad_5C[0x10];
    int color;                      /* 0x6C */
} Moby;

static __inline__ void PulseColor(int *color, float *phase, float dt)
{
    float level;

    if (*phase < 1.0f)
        level = *phase;
    else
        level = 2.0f - *phase;
    *color = 0xFF000000 | (int)(level * 88.0f + 112.0f);
    *phase = *phase + dt;
    if (*phase >= 2.0f)
        *phase = *phase - 2.0f;
}

void TreehouseMonocleTarget_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->type->forms[self->form].id == 0xDD406F08)
        PulseColor(&self->color, &self->state->phase, dt);
}
