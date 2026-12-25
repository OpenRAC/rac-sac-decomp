/* CanActivate__25HenchbotHighStakes_Plaque -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the plaque state when the henchbot is not within one unit of Clank,
 * the plaque is wanted, and the current target is at least four units away.
 * The height difference to Clank is computed and then overwritten with zero.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct PlaqueParams {
    char pad_00[0x4C];
    Moby *clank;                    /* 0x4C */
    char pad_50[4];
    unsigned char wantsPlaque;      /* 0x54 */
} PlaqueParams;

typedef struct PlaqueVars {
    char pad_00[0x54];
    Moby *target;                   /* 0x54 */
} PlaqueVars;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x18];
    PlaqueParams *params;           /* 0x54 */
    PlaqueVars *vars;               /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 delta;

    Subtract(&delta, a, b);
    delta.y = 0.0f;
    return LengthSquared(&delta);
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 delta;

    Subtract(&delta, a, b);
    return LengthSquared(&delta);
}

int CanActivate__25HenchbotHighStakes_Plaque(State *self)
{
    Moby *moby = self->machine->moby;
    PlaqueParams *params = moby->params;
    PlaqueVars *vars = moby->vars;

    if (params->clank != 0 && FlatDistanceSquared(&moby->position, &params->clank->position) < 1.0f)
        return 0;
    if (params->wantsPlaque == 0)
        return 0;
    if (vars->target != 0 && DistanceSquared(&moby->position, &vars->target->position) >= 16.0f)
        return 1;
    return 0;
}
