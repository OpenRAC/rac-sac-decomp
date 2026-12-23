/* Arena4Drain_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the shower drain closed at its own position with nothing caught;
 * fails when one of its links is missing.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Tie;

typedef struct DrainParams {
    Tie *covers[4];             /* 0x00 */
    Moby *unk_10;               /* 0x10 */
} DrainParams;

typedef struct DrainState {
    float opening;              /* 0x00 */
    VEC3 home;                  /* 0x04 */
    Moby *caught[12];           /* 0x10 */
    unsigned int caughtCount;   /* 0x40 */
    unsigned int killCount;     /* 0x44 */
} DrainState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    DrainParams *params;        /* 0x54 */
    DrainState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

enum {
    DRAIN_OPENING,
    DRAIN_OPEN,
    DRAIN_CLOSING,
    DRAIN_CLOSED
};

static __inline__ void CopyVec(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Arena4Drain_Init__FP4Moby(Moby *self)
{
    DrainParams *params = self->params;
    DrainState *state;
    int i;

    for (i = 0; i < 4; i++) {
        if (params->covers[i] == 0)
            return 0;
    }
    if (params->unk_10 == 0)
        return 0;
    state = self->state;
    state->opening = 0.0f;
    state->caughtCount = 0;
    state->killCount = 0;
    CopyVec(&state->home, &self->pos);
    self->mode = DRAIN_CLOSED;
    return 1;
}
