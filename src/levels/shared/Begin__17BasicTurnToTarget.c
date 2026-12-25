/* Begin__17BasicTurnToTarget -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends to the turning animation and stops the turning speed left over from
 * before.
 */

typedef struct Moby Moby;

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct StateMachine {
    char pad_00[0x0C];
    VEC2 *velocity;         /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct BasicTurnToTargetConfig {
    unsigned int anim;      /* 0x00 */
} BasicTurnToTargetConfig;

typedef struct BasicTurnToTarget {
    char pad_00[0x04];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x04];
    const BasicTurnToTargetConfig *config;  /* 0x0C */
} BasicTurnToTarget;

extern VEC3 g_zeroVec3;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Flatten(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

void Begin__17BasicTurnToTarget(BasicTurnToTarget *self)
{
    Moby *moby = self->machine->moby;
    VEC2 *velocity = self->machine->velocity;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    Flatten(velocity, &g_zeroVec3);
}
