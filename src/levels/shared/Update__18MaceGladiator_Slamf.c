/* Update__18MaceGladiator_Slamf -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the gladiator's slam: when the mace comes down near the player, idle
 * gladiators standing in front flinch, and a shock wave spreads from the impact.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    int unk_00;                     /* 0x00 */
    State *active;                  /* 0x04 */
    char pad_08[0x84];
} StateMachine;

typedef struct ArenaMaceGladiatorContent {
    char pad_000[0x2C];
    int shockWave;                  /* 0x02C */
    StateMachine machine;           /* 0x030 */
    State playAnim;                 /* 0x0BC */
    State playAnim2;                /* 0x0D0 */
    State etiquette;                /* 0x0E4 */
    char pad_0F8[0x44];
    State taunt;                    /* 0x13C */
    State melee;                    /* 0x150 */
} ArenaMaceGladiatorContent;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ArenaMaceGladiatorContent *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct ArenaBlackboard {
    int unk_00;                     /* 0x00 */
    unsigned char attackState;      /* 0x04 */
} ArenaBlackboard;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    ArenaBlackboard *blackboard;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct ArenaWindUpMeleeConfig {
    char pad_00[0x18];
    float hitStart;                 /* 0x18 */
    float hitEnd;                   /* 0x1C */
    char pad_20[4];
    float reach;                    /* 0x24 */
    float radius;                   /* 0x28 */
    float height;                   /* 0x2C */
} ArenaWindUpMeleeConfig;

typedef struct Slam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[8];
    const ArenaWindUpMeleeConfig *config;   /* 0x10 */
} Slam;

typedef struct CollSurfaceInfo {
    char data[0x20];
} CollSurfaceInfo;

typedef struct FlatShockWave_Params FlatShockWave_Params;

/* The gladiators of the arena and their number. */
extern Moby *D_L03_003DC7B0;
extern unsigned int D_L03_003DC7B4;
extern FlatShockWave_Params D_L03_003D6D38;
extern int D_L03_00294CD0;
extern float D_L03_00302A44;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *surface, const VEC4 *pos, float length, int mask, int flags);
extern int FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(VEC4 *pos, FlatShockWave_Params *params, int count);
extern void Update__16ArenaWindUpMeleef(Slam *self, float dt);

/* Finds the point a given distance ahead; the height is left to the caller. */
static __inline__ void PointAhead(VEC4 *out, const VEC4 *forward, float distance, const VEC4 *pos)
{
    out->x = pos->x + forward->x * distance;
    out->z = pos->z + forward->z * distance;
}

/* Difference of two points on the ground plane. */
static __inline__ void FlatDelta(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Measures the distance to the floor below a point. */
static __inline__ float GetFloorDistance(const VEC4 *pos)
{
    CollSurfaceInfo surface;
    float distance;

    MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &surface, pos, pos->y - D_L03_00302A44, 0x38, 0);
    return distance;
}

void Update__18MaceGladiator_Slamf(Slam *self, float dt)
{
    ArenaStateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    ArenaMaceGladiatorContent *content = moby->state;
    VEC4 target;

    if (machine->blackboard->attackState == 2) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (time >= self->config->hitStart && time <= self->config->hitEnd) {
            VEC2 delta;

            PointAhead(&target, &moby->forward, self->config->reach, &moby->pos);
            target.y = moby->pos.y + self->config->height;
            target.w = 1.0f;
            FlatDelta(&delta, &target, ENEMYTARGET_GetTargetPos__FUi(0));
            if (delta.x * delta.x + delta.y * delta.y <= self->config->radius * self->config->radius) {
                unsigned int i;

                for (i = 0; i < D_L03_003DC7B4; i++) {
                    Moby *other = &D_L03_003DC7B0[i];

                    if (other != moby && (other->flags & 1)) {
                        VEC2 away;

                        FlatDelta(&away, &moby->pos, &other->pos);
                        if (away.x * other->forward.x + away.y * other->forward.z >= 0.0f
                            && away.x * away.x + away.y * away.y <= 64.0f) {
                            ArenaMaceGladiatorContent *otherContent = other->state;
                            State *active = otherContent->machine.active;

                            if (active == &otherContent->taunt || active == &otherContent->etiquette
                                || active == &otherContent->melee)
                                SetActiveState__12StateMachineP5State(&otherContent->machine,
                                                                      &otherContent->playAnim2);
                        }
                    }
                }
            }
        }
        if (content->shockWave == 0 && time >= 0.33333334f - dt && time <= dt + 0.33333334f) {
            float distance;

            PointAhead(&target, &moby->forward, self->config->reach, &moby->pos);
            target.y = self->config->height;
            distance = GetFloorDistance(&target);
            target.y = self->config->height - distance + 0.1f;
            content->shockWave = FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(
                &target, &D_L03_003D6D38, D_L03_00294CD0);
        }
    }
    Update__16ArenaWindUpMeleef(self, dt);
}
