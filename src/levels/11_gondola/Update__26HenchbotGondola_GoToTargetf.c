/* Update__26HenchbotGondola_GoToTargetf -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a gondola henchbot towards the player, or to a point three units short of him, and
 * keeps it inside the bounds of its gondola.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x94];
    Moby *gondola;                  /* 0x94 */
} HenchbotState;

struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
    char pad_40[0x18];
    HenchbotState *state;           /* 0x58 */
    char pad_5C[0x14];
    float health;                   /* 0x70 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_GoToTarget {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x24];
    int substate;                   /* 0x2C */
} HenchbotGondola_GoToTarget;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC4 *position);
extern void HenchbotGondola_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern void Update__18HenchbotGoToTargetf(HenchbotGondola_GoToTarget *self, float dt);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *position, float radius, unsigned int flags);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC4 *position, int clamp);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC4 *v, const VEC4 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Update__26HenchbotGondola_GoToTargetf(HenchbotGondola_GoToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;
    VEC4 target;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    target.w = 1.0f;
    if (moby->health <= 0.0f) {
        self->substate = 1;
    }
    switch (self->substate) {
    case 1:
        HenchbotGondola_SetNavPoint__FP4MobyP4VEC4(moby, &target);
        break;
    case 0: {
        VEC4 direction;
        VEC4 point;

        Subtract(&direction, &moby->position, &target);
        NormalizeOr(&direction, &moby->forward);
        AddScaled(&point, &target, &direction, 3.0f);
        HenchbotGondola_SetNavPoint__FP4MobyP4VEC4(moby, &point);
        break;
    }
    }
    Update__18HenchbotGoToTargetf(self, dt);
    GU_DamageBreakables__FPC4VEC3fUi(&moby->position, 0.35f, 0);
    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->position, 1);
}
