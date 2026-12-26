/* Arena3SentryTurret_UpdateTargeting__FP4Mobyf -- 1460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the points the turret will shoot at: predicted steps of the player, places around
 * the target or points inside a trigger, then sets the shot count, the delay and the reticles.
 * As in the retail code, the fan of points worked out for a target other than the player is
 * never stored.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct TurretState {
    char pad_00[8];
    MATRIX4 restMatrix;             /* 0x08 */
    int fireMode;                   /* 0x48 */
    int projectileType;             /* 0x4C */
    char pad_50[0x10];
    struct Moby *target;            /* 0x60 */
    VEC3 targets[3];                /* 0x64 */
    Reticle reticles[3];            /* 0x88 */
    unsigned int targetCount;       /* 0x100 */
    unsigned int targetIndex;       /* 0x104 */
    unsigned int shot;              /* 0x108 */
    unsigned int shotCount;         /* 0x10C */
} TurretState;

typedef struct TurretParams {
    struct Moby *trigger;           /* 0x00 */
} TurretParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    TurretParams *params;           /* 0x54 */
    TurretState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x98];
    char predictor[0x7B4];          /* 0x2FC */
    void *constraints;              /* 0xAB0 */
} PLAYER;

extern struct {
    PLAYER *player;
} g_pActivePlayer;
extern const char D_L14_002D3FE0[];
extern const char D_L14_002D4000[];

extern float sqrtf(float x);
extern int rand(void);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const void *self, VEC2 *out,
    unsigned int frames, const void *constraints);
extern void TriggerCollection_GetRandomPointInside__FP4MobyP4VEC3(Moby *trigger, VEC3 *point);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *self, int type, unsigned int a,
    unsigned int b, const void *params);
extern void Arena3SentryTurret_UpdateTargetAngles__FP4Moby(Moby *self);

#define SPREAD_RADIUS 8.0f

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ float Length(const VEC3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(squared);
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * (rand() * 4.6566128730773926e-10f);
}

/* Picks a random place of a circle. */
static __inline__ void RandomInCircle(VEC3 *offset, float radius)
{
    float reach;

    offset->y = 0.0f;
    offset->z = RandRange(-radius, radius);
    reach = sqrtf(radius * radius - offset->z * offset->z);
    offset->x = RandRange(-reach, reach);
}

int Arena3SentryTurret_UpdateTargeting__FP4Mobyf(Moby *self, float dt)
{
    TurretParams *params = self->params;
    TurretState *state = self->state;
    VEC4 point;

    if (state->target == 0 || (state->target->flags & 0xF) != 1) {
        state->target = 0;
        self->mode = 4;
        return 0;
    }
    state->targetCount = 1;
    state->targetIndex = 0;
    Copy(&state->targets[0], (const VEC3 *)&state->target->matrix.row[3]);

    switch (state->fireMode) {
    case 0:
        if (state->target == g_pActivePlayer.player->moby) {
            unsigned int frames = 10;
            unsigned int i;

            for (i = 1; i < 3; i++) {
                Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(g_pActivePlayer.player->predictor,
                    (VEC2 *)&point, frames, g_pActivePlayer.player->constraints);
                Set(&state->targets[i], point.x, state->targets[0].y, point.y);
                if (state->projectileType == 1)
                    frames += 80;
                else
                    frames += 20;
            }
            state->targetCount = 3;
        } else {
            VEC3 toTarget;
            VEC3 spot;
            float distance;
            float angle;
            unsigned int i;

            Sub(&toTarget, (const VEC3 *)&state->target->matrix.row[3], (const VEC3 *)&self->matrix.row[3]);
            distance = Length(&toTarget);
            angle = -0.785398185f;
            for (i = 0; i < 3; i++) {
                Copy(&spot, (const VEC3 *)&state->restMatrix.row[2]);
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&spot, &spot, angle);
                Scale(&spot, &spot, distance);
                Add(&spot, &spot, (const VEC3 *)&self->matrix.row[3]);
                angle += 0.52359879f;
            }
        }
        break;
    case 1: {
        unsigned int i;

        for (i = 1; i < 3; i++) {
            RandomInCircle((VEC3 *)&point, SPREAD_RADIUS);
            Add(&state->targets[i], &state->targets[0], (const VEC3 *)&point);
        }
        state->targetCount = 3;
        break;
    }
    case 2: {
        unsigned int i;

        for (i = 1; i < 3; i++) {
            TriggerCollection_GetRandomPointInside__FP4MobyP4VEC3(params->trigger, (VEC3 *)&point);
            GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&point, 10.0f, 0, 1);
            Copy(&state->targets[i], (const VEC3 *)&point);
        }
        state->targetCount = 3;
        break;
    }
    case 3:
        state->target = 0;
        self->mode = 4;
        return 0;
    }

    {
        unsigned int i;

        for (i = 0; i < state->targetCount; i++)
            GU_ClampToFloor__FP4VEC3fPfb(&state->targets[i], 3.0f, 0, 1);
    }
    Arena3SentryTurret_UpdateTargetAngles__FP4Moby(self);
    state->shot = 0;

    switch (state->projectileType) {
    case 0: {
        unsigned int i;

        state->shotCount = 1;
        self->timer = 0.75f;
        for (i = 0; i < 3; i++)
            Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticles[i], 7, 0x106, 0, D_L14_002D3FE0);
        break;
    }
    case 1: {
        unsigned int i;

        state->shotCount = 2;
        self->timer = 0.0f;
        for (i = 0; i < 3; i++)
            Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticles[i], 7, 0x106, 0, D_L14_002D4000);
        break;
    }
    case 2: {
        unsigned int i;

        state->shotCount = 1;
        self->timer = 1.5f;
        for (i = 0; i < 3; i++)
            Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticles[i], 7, 0x106, 0, D_L14_002D4000);
        break;
    }
    case 3: {
        unsigned int i;

        state->shotCount = 2;
        self->timer = 0.0f;
        for (i = 0; i < 3; i++)
            Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticles[i], 7, 0x106, 0, D_L14_002D3FE0);
        break;
    }
    }
    return 1;
}
