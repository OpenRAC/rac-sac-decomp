/* CanActivate__23HenchbotHighStakes_Turn -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the turn when the henchbot has a target and the angle between its
 * facing and the direction to the target is larger than the configured one.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct TurnVars {
    char pad_00[0x54];
    Moby *target;                   /* 0x54 */
} TurnVars;

struct Moby {
    char pad_00[0x20];
    VEC3 facing;                    /* 0x20 */
    char pad_2C[4];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    TurnVars *vars;                 /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct TurnConfig {
    int unk_00;
    float minCosine;                /* 0x04 */
} TurnConfig;

extern TurnConfig *HenchbotShared_GetTurnConfig__Fv(void);
extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = Dot(v, v);

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

int CanActivate__23HenchbotHighStakes_Turn(State *self)
{
    Moby *moby = self->machine->moby;
    TurnVars *vars = moby->vars;
    TurnConfig *config;
    VEC3 direction;

    if (vars->target == 0)
        return 0;
    config = HenchbotShared_GetTurnConfig__Fv();
    Subtract(&direction, &vars->target->position, &moby->position);
    Normalize(&direction);
    return Dot(&direction, &moby->facing) < config->minCosine;
}
