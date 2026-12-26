/* Arena4Dryer_Init__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the dryer's state, remembers where its model starts and locks its
 * crank bolt; fails when one of its links is missing.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Tie;

typedef struct DryerParams {
    Moby *bolt;                 /* 0x00 */
    Tie *tie;                   /* 0x04 */
    void *unk_08;               /* 0x08 */
} DryerParams;

typedef struct DryerState {
    VEC3 home;                  /* 0x00 */
    float height;               /* 0x0C */
    Moby *enemies[12];          /* 0x10 */
    float heights[12];          /* 0x40 */
    float radii[12];            /* 0x70 */
    float angles[12];           /* 0xA0 */
    unsigned int enemyCount;    /* 0xD0 */
    unsigned int suckedCount;   /* 0xD4 */
    float emitCount;            /* 0xD8 */
    unsigned int burnSound;     /* 0xDC */
    unsigned char deactivated;  /* 0xE0 */
} DryerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    DryerParams *params;        /* 0x54 */
    DryerState *state;          /* 0x58 */
};

extern void BoltCrankBolt_Completed__FP4Mobyb(Moby *bolt, int disable);

static __inline__ void CopyVec(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Arena4Dryer_Init__FP4Moby(Moby *self)
{
    DryerParams *params = self->params;
    DryerState *state = self->state;
    int i;

    if (params->bolt == 0)
        return 0;
    if (params->tie == 0)
        return 0;
    if (params->unk_08 == 0)
        return 0;
    for (i = 0; i < 12; i++)
        state->enemies[i] = 0;
    state->enemyCount = 0;
    state->suckedCount = 0;
    state->height = 0.0f;
    state->emitCount = 0.0f;
    state->deactivated = 0;
    state->burnSound = 0;
    CopyVec(&state->home, &params->tie->pos);
    BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
    return 1;
}
