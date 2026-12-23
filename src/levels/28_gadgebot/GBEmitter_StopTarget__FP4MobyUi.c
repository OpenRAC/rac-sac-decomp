/* GBEmitter_StopTarget__FP4MobyUi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and frees the three beams to one target and forgets it; when no target
 * is left, the emitter's own energy target is removed too.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float charge;                   /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct EmitterState {
    char pad_00[0x14];
    Moby *targets[3];               /* 0x14 */
    struct Electric_Data *beams[3][3];  /* 0x20 */
    int targetCount;                /* 0x44 */
    unsigned int energyTarget;      /* 0x48 */
} EmitterState;

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);
extern void GBEnergy_RemoveTarget__FUi(unsigned int target);

void GBEmitter_StopTarget__FP4MobyUi(Moby *self, unsigned int index)
{
    EmitterState *state = self->state;
    unsigned int i;

    state->targetCount--;
    for (i = 0; i < 3; i++) {
        if (state->beams[index][i] != 0) {
            Electric_Stop__FP13Electric_Data(state->beams[index][i]);
            Electric_FreePooledData__FP13Electric_Data(state->beams[index][i]);
        }
    }
    state->targets[index] = 0;
    if (state->targetCount == 0 && state->energyTarget != 0) {
        GBEnergy_RemoveTarget__FUi(state->energyTarget);
        state->energyTarget = 0;
    }
}
