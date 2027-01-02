/* Drone_Update__FP4Mobyf -- 828 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the drone: alert detection and the state changes it causes, the state
 * machine, the hover above the ground and the sighting of the hero.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct State {
    int field_00;
} State;

typedef struct StateMachine {
    int field_00;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct AlertData {
    char pad_00[0x10];
    int alerted;                    /* 0x10 */
    char pad_14[0xC];
} AlertData;

typedef struct DroneParams {
    char pad_00[0x34];
    Moby *alert;                    /* 0x34 */
} DroneParams;

typedef struct DroneState {
    char pad_00[0x20];
    AlertData alert;                /* 0x20 */
    char pad_40[0x94];
    VEC3 lastPos;                   /* 0xD4 */
    VEC3 moved;                     /* 0xE0 */
    float hoverHeight;              /* 0xEC */
    float hoverSpeed;               /* 0xF0 */
    char pad_F4[2];
    unsigned char armed;            /* 0xF6 */
    char pad_F7[5];
    StateMachine machine;           /* 0xFC */
    char pad_104[0x44];
    State idle;                     /* 0x148 */
    char pad_14C[0xC];
    State arm;                      /* 0x158 */
    char pad_15C[0x10];
    State disarm;                   /* 0x16C */
    char pad_170[0x50];
    State state_1C0;                /* 0x1C0 */
    char pad_1C4[0x2C];
    State state_1F0;                /* 0x1F0 */
} DroneState;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern const char D_L16_002B8B18[];
extern float D_L16_002E4444;

extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    Moby *alert, Moby *moby, const void *config, AlertData *data, const MATRIX4 *matrix,
    unsigned int level);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category,
    int mask, Moby *filter);
extern int rand(void);
extern float fabsf(float x);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int index);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *pos, int a, int b);
extern int Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *alert, Moby *moby, const MATRIX4 *matrix, const VEC4 *target, const void *config,
    int alerted, unsigned int level);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *alert, const VEC3 *point);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    *x = n + goal;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return fabsf(a - b) <= tolerance;
}

static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return Random() * range + min;
}

/* Readies the weapon when the drone has to wake up. */
static __inline__ void ArmIf(DroneState *state, unsigned char wake)
{
    if (wake)
        SetActiveState__12StateMachineP5State(&state->machine, &state->arm);
}

/* The drone keeps its height in the states that move it themselves. */
static __inline__ int IsHovering(const DroneState *state, const StateMachine *machine)
{
    const State *current = machine->current;

    return current != &state->idle && current != &state->state_1F0 && current != &state->state_1C0;
}

/* Bobs at a changing height above the ground. */
static __inline__ void Hover(Moby *self, DroneState *state, VEC3 *pos)
{
    float distance;
    CollSurfaceInfo surface;
    unsigned char hit;

    hit = MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
        &distance, &surface, pos, pos->y - D_L16_002E4444, 8, 0, self);
    if (hit) {
        unsigned char arrived;

        SpringTo(&self->matrix.pos.y, &state->hoverSpeed,
                 self->matrix.pos.y - distance + 0.3f + state->hoverHeight, 7.0f * (1.0f / 25.0f),
                 0.79188955f);
        arrived = IsNear(distance, state->hoverHeight + 0.3f, 0.03f);
        if (arrived)
            state->hoverHeight = RandomRange(0.1f, 0.5f);
    }
}

static __inline__ void LookForHero(Moby *self, DroneParams *params, DroneState *state)
{
    VEC4 target;

    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(ENEMYTARGET_GetTargetMoby__FUi(0), &target, 0, 1);
    if (Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
            params->alert, self, &self->matrix, &target, D_L16_002B8B18,
            state->alert.alerted != 0, 2))
        Alert_SetAlerted__FP4MobyPC4VEC3(params->alert, ENEMYTARGET_GetTargetPos__FUi(0));
}

void Drone_Update__FP4Mobyf(Moby *self, float dt)
{
    DroneState *state = self->state;
    DroneParams *params = self->params;
    State *current;
    int hovering;

    Vec3Copy(&state->lastPos, &self->matrix.pos);
    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
        params->alert, self, D_L16_002B8B18, &state->alert, &self->matrix, 2);
    current = state->machine.current;
    ArmIf(state, state->alert.alerted != 0 && !state->armed && current != &state->idle);
    if (state->alert.alerted == 0 && state->armed && current != &state->idle)
        SetActiveState__12StateMachineP5State(&state->machine, &state->disarm);
    self->matrix.pos.y -= 0.3f;
    Update__12StateMachinef(&state->machine, dt);
    if (self->flags & 6)
        return;
    hovering = IsHovering(state, &state->machine);
    self->matrix.pos.y += 0.3f;
    if (hovering)
        Hover(self, state, &self->matrix.pos);
    MOBY_Moved__FP4Moby(self);
    LookForHero(self, params, state);
    Vec3Sub(&state->moved, &state->lastPos, &self->matrix.pos);
}
