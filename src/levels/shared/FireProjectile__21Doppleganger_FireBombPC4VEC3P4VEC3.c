/* FireProjectile__21Doppleganger_FireBombPC4VEC3P4VEC3 -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a fan of mortar bombs, spread evenly around the forward direction, and
 * restarts the attack delay when at least one was launched. The aim direction
 * is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Doppleganger_Attack {
    char pad_00[0xC];
    float delay;                    /* 0x0C */
} Doppleganger_Attack;

typedef struct FireBombConfig {
    char pad_00[8];
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
} FireBombConfig;

typedef struct DopplegangerState {
    char pad_00[0x19C];
    Doppleganger_Attack attack;     /* 0x19C */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x10];
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    char pad_30[0x28];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_FireBomb {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    FireBombConfig *config;         /* 0x10 */
    char pad_14[4];
    unsigned int count;             /* 0x18 */
    float spacing;                  /* 0x1C */
} Doppleganger_FireBomb;

extern float cosf(float x);
extern float sqrtf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern Moby *DopplegangerMortar_Spawn__FP4MobyPC4VEC3T1ff(Moby *moby, const VEC3 *pos, const VEC3 *dir, float a, float b);
extern void IHaveAttacked__19Doppleganger_Attack(Doppleganger_Attack *attack);

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RotateAround(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle)
{
    float cosine = cosf(angle);
    float sine = SineFromCosine(angle, cosine);

    RotateVec3__FP4VEC3PC4VEC3T1ff(out, v, axis, sine, cosine);
}

void FireProjectile__21Doppleganger_FireBombPC4VEC3P4VEC3(Doppleganger_FireBomb *self, const VEC3 *pos, VEC3 *aim)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;
    int fired = 0;
    float half = self->spacing * ((float)self->count - 1.0f) * 0.5f;
    unsigned int i;

    for (i = 0; i < self->count; i++) {
        VEC3 dir;
        const VEC3 *forward = (const VEC3 *)&moby->forward;
        const VEC3 *up = (const VEC3 *)&moby->up;

        RotateAround(&dir, forward, up, -half + self->spacing * (float)i);
        if (DopplegangerMortar_Spawn__FP4MobyPC4VEC3T1ff(moby, pos, &dir, self->config->field_0C, self->config->field_08))
            fired = 1;
    }
    if (fired)
        IHaveAttacked__19Doppleganger_Attack(&state->attack);
}
