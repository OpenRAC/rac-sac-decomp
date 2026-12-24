/* CalcLedgeSidePos__9LedgeGrabbP4VEC3T2 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the two ends of the probe used to follow the ledge sideways: a point ahead
 * of the player at ledge height, and the same point half a unit to one side (the
 * other one when the flag is set).
 *
 * Adapted from rac-sac-decomp src/levels/shared/LEDGEGRAB_CalcLedgeSidePos__FP7RATCHETbP4VEC3T2.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *player;                           /* 0x10 */
} StateMachine;

typedef struct LedgeGrabConfig {
    char pad_00[0x24];
    float endHeight;                        /* 0x24 */
    char pad_28[0x0C];
    float endDepth;                         /* 0x34 */
    float sideHeight;                       /* 0x38 */
    float sideDepth;                        /* 0x3C */
} LedgeGrabConfig;

typedef struct LedgeGrab {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    VEC3 forward;                           /* 0x0C: into the ledge */
    VEC3 side;                              /* 0x18: along the ledge */
    char pad_24[0x14];
    const LedgeGrabConfig *config;          /* 0x38 */
} LedgeGrab;

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void CalcLedgeSidePos__9LedgeGrabbP4VEC3T2(LedgeGrab *self, int flip, VEC3 *start, VEC3 *end)
{
    Moby *player = self->machine->player;
    float k = 0.5f;
    VEC3 side;
    VEC3 forward;

    Copy(start, &player->pos);
    start->y += self->config->sideHeight;
    if (flip) {
        k = -k;
    }
    Scale(&side, &player->right, k);
    Scale(&forward, &self->forward, self->config->sideDepth);
    Add(start, start, &forward);
    Add(end, start, &side);
}
