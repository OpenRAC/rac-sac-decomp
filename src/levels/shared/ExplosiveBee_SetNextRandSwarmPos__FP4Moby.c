/* ExplosiveBee_SetNextRandSwarmPos__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next random point of a bee: above the player for the kinds 3 and 5,
 * around its swarm for the others.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct BeeState {
    VEC3 swarmPos;                  /* 0x00 */
    char pad_0C[0x30];
    Moby *swarm;                    /* 0x3C */
    char pad_40[0x70];
    int kind;                       /* 0xB0 */
} BeeState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    BeeState *state;                /* 0x58 */
};

extern Moby *g_pActivePlayer;

extern void ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *center, float radius);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ExplosiveBee_SetNextRandSwarmPos__FP4Moby(Moby *self)
{
    BeeState *state = self->state;

    if (state->kind == 3 || state->kind == 5) {
        VEC3 center;

        Copy(&center, &g_pActivePlayer->pos);
        center.y += 0.75f;
        ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(&state->swarmPos, &center, 0.5f);
    } else {
        Moby *swarm = state->swarm;
        float radius = 0.5f;

        if (state->kind == 2)
            radius = 1.5f;
        ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(&state->swarmPos, &swarm->pos, radius);
    }
}
