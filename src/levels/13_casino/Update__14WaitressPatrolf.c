/* Update__14WaitressPatrolf -- 1316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the waitress along her path. At a table she takes back the empty drink,
 * if there is one, then serves a new one and walks on.
 * The animation time read while she serves is not used, and the timer that has
 * just reached zero is set to zero again before she serves.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct CurvePoint {
    VEC3 pos;    /* 0x0 */
    float *data; /* 0xC */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points; /* 0x4 */
} Curve;

typedef struct AnimLayer {
    char pad_00[0x3C];
    int field_3C; /* 0x3C */
} AnimLayer;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed; /* 0x10 */
    char pad_14[4];
    unsigned short flags; /* 0x18 */
    char pad_1A[0xA2];
    AnimLayer *layer; /* 0xBC */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[6];
    unsigned char phase; /* 0x46 */
    char pad_47;
    MobyAnim *anim; /* 0x48 */
    char pad_4C[0xC];
    struct WaitressState *state; /* 0x58 */
} Moby;

typedef struct WaitressState {
    char pad_00[0x64];
    Moby *tray;      /* 0x64 */
    Moby *drinks[3]; /* 0x68 */
    Moby *heldDrink; /* 0x74 */
} WaitressState;

typedef struct EnemyPatrolConfig {
    unsigned int anim; /* 0x0 */
    char pad_04[4];
    float nearDistance; /* 0x8 */
    float speed;        /* 0xC */
} EnemyPatrolConfig;

typedef struct PatrolData {
    VEC3 target; /* 0x00 */
    char pad_0C[4];
    unsigned char point; /* 0x10 */
} PatrolData;

typedef struct StateContext {
    char pad_00[0xC];
    PatrolData *data; /* 0x0C */
    Moby *moby;       /* 0x10 */
} StateContext;

typedef struct VirtualMethod {
    short delta; /* 0x0 */
    short index; /* 0x2 */
    void (*function)(void *self); /* 0x4 */
} VirtualMethod;

/* The two method names describe what the calls do here; they are not proven. */
typedef struct WaitressPatrolVtable {
    VirtualMethod inherited[15];
    VirtualMethod finishPath; /* 0x78 */
    VirtualMethod goToPoint;  /* 0x80 */
} WaitressPatrolVtable;

typedef struct WaitressPatrol {
    char pad_00[4];
    StateContext *context;              /* 0x04 */
    const WaitressPatrolVtable *vtable; /* 0x08 */
    const EnemyPatrolConfig *config;    /* 0x0C */
    const Curve *curve;                 /* 0x10 */
    char pad_14[0x10];
    unsigned char slot; /* 0x24 */
    unsigned int timer; /* 0x28 */
} WaitressPatrol;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 D_L13_0029F938[];

extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve, unsigned char *point, float step, int loop, VEC3 *direction, float *distance, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int WaitressTray_IsDrinkReady__FP4Moby(Moby *tray);
extern void WaitressTray_GetNextDrinkReady__FP4Moby(Moby *tray);
extern void WaitressTray_PlaceDrinkOnTray__FP4MobyT0(Moby *tray, Moby *drink);
extern Moby *WaitressTray_RemoveDrinkToServe__FP4Moby(Moby *tray);

#define CALL_VIRTUAL(object, method) \
    ((object)->vtable->method.function((char *)(object) + (object)->vtable->method.delta))

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void ResetColumnW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void PlayAnim(Moby *moby, unsigned int anim)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = 1.0f;
}

static __inline__ void SetAnimLayer(Moby *moby, int value)
{
    AnimLayer *layer = moby->anim->layer;

    if (layer != 0)
        layer->field_3C = value;
}

static __inline__ void SetPhase(Moby *moby, unsigned char phase)
{
    moby->phase = phase;
}

/* The path point moves twice as fast while the waitress is close to it. */
static __inline__ float GetStep(const EnemyPatrolConfig *config, float distance)
{
    if (distance <= config->nearDistance)
        return config->speed * 2.0f;
    return config->speed;
}

static __inline__ void StartServing(WaitressPatrol *self, Moby *moby)
{
    self->timer = 0;
    PlayAnim(moby, 0xB);
    SetPhase(moby, 2);
}

void Update__14WaitressPatrolf(WaitressPatrol *self, float dt)
{
    StateContext *context = self->context;
    Moby *moby = context->moby;
    PatrolData *data = context->data;
    WaitressState *state = moby->state;

    switch (moby->phase) {
    case 0: {
        float distance = DistanceSquared(&data->target, (VEC3 *)&moby->matrix.pos);

        if (distance < 4.0f) {
            float step = GetStep(self->config, distance);
            int point = data->point;
            int next;

            if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&data->target, self->curve, &data->point, step, 1, 0, 0, 1)) {
                CALL_VIRTUAL(self, finishPath);
            } else {
                CALL_VIRTUAL(self, goToPoint);
                next = data->point;
                if (point != next) {
                    float *stop = self->curve->points[next].data;

                    if (stop != 0) {
                        self->slot = (unsigned int)*stop % 3;
                        if (state->drinks[self->slot] != 0) {
                            self->timer = 99;
                            PlayAnim(moby, 0xB);
                            SetAnimLayer(moby, 3);
                            SetPhase(moby, 1);
                        } else {
                            StartServing(self, moby);
                            if (self->slot == 0 && !WaitressTray_IsDrinkReady__FP4Moby(state->tray))
                                WaitressTray_GetNextDrinkReady__FP4Moby(state->tray);
                        }
                    }
                }
            }
        } else {
            CALL_VIRTUAL(self, goToPoint);
        }
        break;
    }
    case 1:
        self->timer--;
        if (self->timer == 70) {
            state->heldDrink = state->drinks[self->slot];
            state->drinks[self->slot] = 0;
        } else if (self->timer == 37) {
            WaitressTray_PlaceDrinkOnTray__FP4MobyT0(state->tray, state->heldDrink);
            state->heldDrink = 0;
        } else if (self->timer == 15) {
            WaitressTray_GetNextDrinkReady__FP4Moby(state->tray);
        } else if (self->timer == 0) {
            StartServing(self, moby);
        }
        break;
    case 2:
        self->timer++;
        MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (self->timer == 28) {
            state->heldDrink = WaitressTray_RemoveDrinkToServe__FP4Moby(state->tray);
        } else if (self->timer == 61) {
            if (moby->anim->flags & 1)
                Copy3(&state->heldDrink->matrix.pos, &D_L13_0029F938[(int)*self->curve->points[data->point].data]);
            Copy3(&state->heldDrink->matrix.forward, &G_UpVector);
            Copy3(&state->heldDrink->matrix.right, &G_LeftVector);
            Cross(&state->heldDrink->matrix.up, &state->heldDrink->matrix.forward, &state->heldDrink->matrix.right);
            ResetColumnW(&state->heldDrink->matrix);
            state->drinks[self->slot] = state->heldDrink;
            state->heldDrink = 0;
        } else if (self->timer == 88) {
            if (self->slot + 1 < 3 && state->drinks[self->slot + 1] == 0)
                WaitressTray_GetNextDrinkReady__FP4Moby(state->tray);
        } else if (self->timer > 88) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xC, 0.125f, 0, 1, 0.0f);
                SetPhase(moby, 0);
            }
        }
        break;
    }
}
