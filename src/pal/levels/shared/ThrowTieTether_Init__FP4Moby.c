/* ThrowTieTether_Init__FP4Moby -- 664 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a tether: random glows on its strands, the number of strands, the time of the
 * first flash, and its grid link, visibility and colour.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    struct Moby *moby;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct TetherState {
    WorldGridIntersectResult link;  /* 0x000 */
    char pad_008[0x240];
    float glowPosition[3][2];       /* 0x248, fraction of the way to the anchor */
    float glowSpeed[3][2];          /* 0x260 */
    unsigned char active[3];        /* 0x278 */
    VEC3 ends[3];                   /* 0x27C, loose ends of the strands */
    float nextFlash;                /* 0x2A0 */
    unsigned char strandCount;      /* 0x2A4 */
} TetherState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x09];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    TetherState *state;             /* 0x58 */
    char pad_5C[0x08];
    int flags;                      /* 0x64 */
    char pad_68[0x04];
    unsigned int color;             /* 0x6C */
    char pad_70[0x04];
    unsigned short groupMask;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

extern unsigned int g_frameCount;

extern int rand(void);
extern unsigned char ThrowTieTether_GetNumberOfValidCables__FP4Moby(Moby *self);

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ float RandomRange(float base, float range)
{
    return rand() * 4.65661287e-10f * range + base;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

/* Returns a random speed in either direction. */
static __inline__ float RandomSpeed(float base, float range)
{
    float speed = rand() * 4.65661287e-10f * range;
    int sign = RandomInt(2);

    return (speed + base) * (sign * 2.0f + -1.0f);
}

int ThrowTieTether_Init__FP4Moby(Moby *self)
{
    TetherState *state = self->state;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 3; i++) {
        state->active[i] = 0;
        CopyVector(&state->ends[i], &self->pos);
        for (j = 0; j < 2; j++) {
            state->glowPosition[i][j] = rand() * 4.65661287e-10f;
            state->glowSpeed[i][j] = RandomSpeed(0.005f, 0.03f - 0.005f);
        }
    }
    self->drawDistance = 60;
    self->updateDistance = 60;
    state->strandCount = ThrowTieTether_GetNumberOfValidCables__FP4Moby(self);
    state->nextFlash = g_frameCount + RandomRange(8.0f, 10.0f);
    state->link.kind = 2;
    state->link.index = 0xFFFF;
    state->link.moby = self;
    if (self->mode == 3) {
        self->flags |= 0x20;
    } else {
        self->flags &= ~0x20;
    }
    if (state->strandCount < 3) {
        self->groupMask = 0xFF;
    }
    self->color = 0xFFFFFFFF;
    return 1;
}
