/* Elevator_Update__FP4Mobyf -- 1564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an elevator: spawns its button, waits for the hero or the button, then
 * moves the platform smoothly between its two ends and carries the hero along.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct ElevatorPath {
    int unk_00;
    VEC4 *points;                           /* 0x04, the two ends */
} ElevatorPath;

typedef struct ElevatorParams {
    ElevatorPath *path;                     /* 0x00 */
    char pad_04[8];
    unsigned char hasButton;                /* 0x0C */
    unsigned char needsHero;                /* 0x0D */
    char pad_0E[2];
    float speed;                            /* 0x10 */
    unsigned char drawDistance;             /* 0x14 */
    char pad_15[7];
    float clearRadius;                      /* 0x1C */
} ElevatorParams;

struct Moby;

typedef struct ElevatorState {
    char pad_00[8];
    struct Moby *button;                    /* 0x08 */
    unsigned char armed;                    /* 0x0C */
    unsigned char matchedHero;              /* 0x0D */
} ElevatorState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    ElevatorParams *params;                 /* 0x54 */
    ElevatorState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float progress;                         /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;             /* 0x76 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x198];
    float groundY;                          /* 0x1D4 */
    float floorY;                           /* 0x1D8 */
    float fallSpeed;                        /* 0x1DC */
    char pad_1E0[0x4C];
    Moby *groundMoby;                       /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x60];
    VEC3 push;                              /* 0x2C8 */
    char pad_2D4[0xD4];
    VEC3 carry;                             /* 0x3A8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern Moby *Button_Spawn__FP7MATRIX4P4Mobyb(void *matrix, Moby *owner, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void func_L22_0D6DA0(Moby *moby, int mode);
extern int Elevator_CheckActivate__FP4Moby(Moby *moby);
extern int Elevator_IsPlayerOnOrOver__FP4Mobyf(Moby *moby, float height);
extern int Elevator_DoMatchHero__FP4Moby(Moby *moby);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const void *m, int hint);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const void *v);
extern void Elevator_Moved__FP4Moby(Moby *moby);
extern void Button_SetPos__FP4MobyP4VEC3(Moby *button, const VEC3 *pos);

typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ unsigned char NearlyEqual(float a, float b)
{
    Bool8 near;

    near.value = __builtin_fabsf(a - b) <= 1e-5f;
    return near.value;
}

static __inline__ unsigned char NearlyZero(float a)
{
    Bool8 near;

    near.value = __builtin_fabsf(a) <= 1e-5f;
    return near.value;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float ClampFloat(const float *value, float low, float high)
{
    return *Clamp(value, &low, &high);
}

static __inline__ unsigned char IsPressed(const Moby *button)
{
    return button->mode != 1;
}

/* Eases from a to b, slow at both ends. */
static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.999f) {
        return *b;
    }
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ void SmoothStepVec(VEC3 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = SmoothStep(&a->x, &b->x, t);
    out->y = SmoothStep(&a->y, &b->y, t);
    out->z = SmoothStep(&a->z, &b->z, t);
}

static __inline__ void SubVec(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddVec(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void ClearColumn(MATRIX4 *m)
{
    m->m[0][3] = 0.0f;
    m->m[1][3] = 0.0f;
    m->m[2][3] = 0.0f;
    m->m[3][3] = 1.0f;
}

void Elevator_Update__FP4Mobyf(Moby *moby, float dt)
{
    ElevatorParams *params = moby->params;
    ElevatorState *state = moby->state;

    switch (moby->mode) {
    case 0:
        if (params->hasButton) {
            Moby *button = Button_Spawn__FP7MATRIX4P4Mobyb(moby, moby, 1);

            if (button == 0) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                return;
            }
            state->button = button;
        }
        func_L22_0D6DA0(moby, 1);
        moby->drawDistance = params->drawDistance;
        break;
    case 1:
        if (state->armed) {
            if (Elevator_CheckActivate__FP4Moby(moby)) {
                func_L22_0D6DA0(moby, 2);
                return;
            }
        } else if (state->button != 0) {
            if (IsPressed(state->button)) {
                state->armed = 1;
            }
        } else if (!Elevator_IsPlayerOnOrOver__FP4Mobyf(moby, 5.0f)) {
            state->armed = 1;
        }
        if (Elevator_DoMatchHero__FP4Moby(moby)) {
            func_L22_0D6DA0(moby, 2);
            state->matchedHero = 1;
        }
        break;
    case 2: {
        PLAYER *player = g_pActivePlayer;
        ElevatorPath *path = params->path;
        VEC3 *pos;
        VEC4 local;
        MATRIX4 inverse;
        VEC4 moved;
        VEC3 delta;
        float step;
        int onBoard;
        unsigned char noRadius;

        if (params->needsHero && !state->matchedHero && !Elevator_IsPlayerOnOrOver__FP4Mobyf(moby, 5.0f)) {
            return;
        }
        noRadius = NearlyZero(params->clearRadius);
        pos = &moby->pos;
        if (!noRadius && player->pos.y < moby->pos.y) {
            float dx = player->pos.x - pos->x;
            float dz = player->pos.z - pos->z;

            if (dx * dx + dz * dz <= params->clearRadius * params->clearRadius) {
                return;
            }
        }
        step = params->speed;
        if (moby->phase != 0) {
            step = -step;
        }
        onBoard = Elevator_IsPlayerOnOrOver__FP4Mobyf(moby, 5.0f);
        if (onBoard) {
            VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, moby, 0);
            ClearColumn(&inverse);
            VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&local, &inverse, &player->pos);
        }
        moby->progress += step;
        moby->progress = ClampFloat(&moby->progress, 0.0f, 1.0f);
        SmoothStepVec(pos, &path->points[0], &path->points[1], moby->progress);
        Elevator_Moved__FP4Moby(moby);
        if (state->button != 0) {
            Button_SetPos__FP4MobyP4VEC3(state->button, pos);
        }
        if (onBoard) {
            VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&moved, moby, &local);
            SubVec(&delta, &moved, &player->pos);
            if (player->groundMoby == moby && (player->flags & 2)) {
                player->floorY = player->groundY = moby->pos.y;
                player->pos.y = moby->pos.y;
                player->fallSpeed = 0.0f;
            } else {
                AddVec(&player->push, &delta);
            }
            AddVec(&player->carry, &delta);
        }
        player->flags |= 0x800000;
        if ((moby->phase == 0 && NearlyEqual(moby->progress, 1.0f)) ||
            (moby->phase == 1 && NearlyZero(moby->progress))) {
            func_L22_0D6DA0(moby, 1);
        }
        break;
    }
    }
}
