/* CanActivate__10HBA_Attack -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the attack when the henchbot has a target within reach on the ground
 * plane.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct HenchbotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    struct HenchbotState *state; /* 0x58 */
} Moby;

typedef struct HenchbotState {
    char pad_00[0x11C];
    Moby *target;               /* 0x11C */
} HenchbotState;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct HBA_Attack {
    int unk_00;
    StateContext *context;      /* 0x04 */
} HBA_Attack;

extern float D_L04_002CD150;    /* squared reach */

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int CanActivate__10HBA_Attack(HBA_Attack *self)
{
    Moby *moby = self->context->moby;
    Moby *target = moby->state->target;

    if (!target)
        return 0;
    if (DistanceSquaredXZ(&target->pos, &moby->pos) <= D_L04_002CD150)
        return 1;
    return 0;
}
