/* Lvl04EggBuilding_Init__FP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Remembers where the egg building stands and how far it has to turn, and sinks
 * its rubble below the ground.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[3];
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct EggBuildingParams {
    Moby *target;                   /* 0x00 */
    Moby *rubble;                   /* 0x04 */
} EggBuildingParams;

typedef struct EggBuildingState {
    VEC3 startPos;                  /* 0x00 */
    VEC3 startUp;                   /* 0x0C */
    float turned;                   /* 0x18 */
    float angle;                    /* 0x1C */
    float rubbleHeight;             /* 0x20 */
    unsigned char unk_24;           /* 0x24 */
    unsigned char unk_25;           /* 0x25 */
} EggBuildingState;

extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Lvl04EggBuilding_Init__FP4Moby(Moby *self)
{
    EggBuildingState *state = self->state;
    EggBuildingParams *params = self->params;

    CopyVector(&state->startPos, (const VEC3 *)&self->pos);
    CopyVector(&state->startUp, (const VEC3 *)&self->up);
    self->updateDistance = 80;
    self->flags |= 0x10;
    state->angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&state->startUp,
                                                        (const VEC3 *)&params->target->up, 0);
    state->turned = 0.0f;
    state->unk_24 = 0;
    state->unk_25 = 0;
    self->timer = 0.5f * 25.0f;
    if (params->rubble != 0) {
        state->rubbleHeight = params->rubble->pos.y;
        params->rubble->pos.y -= 3.25f;
    } else {
        state->rubbleHeight = 0.0f;
    }
    return 1;
}
