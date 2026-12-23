/* DroneSpawner_Update__FP4Mobyf -- 1508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the drone spawner: pulls in a cuff link bomb that enters its mouth,
 * throws out scraps while the player is near and releases new drones as long
 * as fewer than the allowed number are alive.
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

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    int field_10;                   /* 0x10 */
    int (*spawn)(struct Moby *moby); /* 0x14 */
    char pad_18[0x24];
    unsigned int count;             /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct Curve {
    int field_00;                   /* 0x00 */
    VEC3 *points;                   /* 0x04 */
} Curve;

typedef struct ControllerEntry {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} ControllerEntry;

typedef struct ControllerState {
    ControllerEntry entries[12];    /* 0x00 */
} ControllerState;

/* Links and settings handed on to every drone. */
typedef struct DroneParams {
    char pad_00[0x10];
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    int field_18;                   /* 0x18 */
    char pad_1C[0x16];
    unsigned char field_32;         /* 0x32 */
    char pad_33;
    Moby *alert;                    /* 0x34 */
    Moby *controller;               /* 0x38 */
    char pad_3C[4];
    Curve *intro;                   /* 0x40 */
    unsigned char field_44;         /* 0x44 */
} DroneParams;

typedef struct DroneSpawnerParams {
    void *bombTrigger;              /* 0x00 */
    void *trigger_04;               /* 0x04 */
    Moby *moby_08;                  /* 0x08 */
    void *playerTrigger;            /* 0x0C */
    char pad_10[0x10];
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
    int field_28;                   /* 0x28 */
    char pad_2C[0x16];
    unsigned char field_42;         /* 0x42 */
    char pad_43;
    Moby *controller;               /* 0x44 */
    Moby *alert;                    /* 0x48 */
    Curve *intro;                   /* 0x4C */
    char pad_50[4];
    unsigned int maxDrones;         /* 0x54 */
    unsigned char field_58;         /* 0x58 */
    unsigned char needsAlert;       /* 0x59 */
    char pad_5A[6];
    Moby *scrapOrigin;              /* 0x60 */
} DroneSpawnerParams;

typedef struct DroneSpawnerState {
    char pad_00[8];
    VEC3 pull;                      /* 0x08 */
    Moby *bomb;                     /* 0x14 */
    int field_18;                   /* 0x18 */
    float glowTime;                 /* 0x1C */
    float scrapTime;                /* 0x20 */
    unsigned int readyCount;        /* 0x24 */
} DroneSpawnerState;

extern const VEC3 D_L16_002B8D20;
extern unsigned int D_L16_003BF100;
extern PLAYER *g_pActivePlayer;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void CuffLinkBomb_ForceDelayed__FP4Moby(Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC4 *out, const MATRIX4 *m, const VEC3 *v);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC4 *pos, unsigned int texture,
    float width, float height, unsigned int color, int blend, float bias, int flag);
extern int MOBY_GetEnemyCanUpdate__Fv(void);
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *alert, VEC3 *point);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *alert, const VEC3 *point);
extern int rand(void);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a,
    const MATRIX4 *b);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int model,
    const MATRIX4 *m, int flag);
extern void DroneScraps_SetOwner__FP4MobyT0P4VEC3(Moby *scrap, Moby *owner, VEC3 *pull);
extern void DroneSpawner_DrawSpawnEffect__FP4Moby(Moby *moby);

#define POS(m) ((VEC3 *)&(m)->matrix.row[3])

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void Matrix4Copy(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    return Random() * (max - min) + min;
}

static __inline__ unsigned int CountDrones(const Moby *controller)
{
    const ControllerState *state = controller->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->entries[i].moby != 0)
            count++;
    }
    return count;
}

static __inline__ void DrawGlow(const Moby *self)
{
    VEC4 pos;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L16_002B8D20);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, D_L16_003BF100, 1.25f, 0.8f, 0xFF0044FF, 0,
                                            0.3f, 0);
}

/* Creates one of the five scrap models. */
static __inline__ Moby *CreateScrap(const MATRIX4 *matrix)
{
    float pick = Random();

    if (pick <= 0.2f)
        return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x88407440, 0x5F25DDF9, matrix, 0);
    if (pick <= 0.4f)
        return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x88407440, 0xEAC543BD, matrix, 0);
    if (pick <= 0.6f)
        return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x88407440, 0x5CEEB4BD, matrix, 0);
    if (pick <= 0.8f)
        return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x88407440, 0x1F69F834, matrix, 0);
    return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x88407440, 0xEBD2F04E, matrix, 0);
}

/* Creates a scrap turned to a random direction. */
#define THROW_SCRAP(origin)                                                          \
    ({                                                                               \
        MATRIX4 matrix;                                                              \
        MATRIX4 turn;                                                                \
        float angle = RandomRange(0.0f, 6.2831855f);                                 \
                                                                                     \
        VEC_ConstructRotYMat4__FP7MATRIX4f(&turn, angle);                            \
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&matrix, &turn, (origin));       \
        CreateScrap(&matrix);                                                        \
    })

static __inline__ void SpawnDrone(Moby *self, const DroneSpawnerParams *params)
{
    MATRIX4 matrix;
    Moby *drone;

    Matrix4Copy(&matrix, &self->matrix);
    Vec3Copy((VEC3 *)&matrix.row[3], params->intro->points);
    drone = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x19DFD3D4, 0x19DFD3D4, &matrix, 0);
    if (drone != 0) {
        DroneParams *out = drone->params;
        int failed;

        out->field_18 = params->field_28;
        out->field_14 = params->field_24;
        out->field_32 = params->field_42;
        out->field_10 = params->field_20;
        out->alert = params->alert;
        out->controller = params->controller;
        out->field_44 = params->field_58;
        out->intro = params->intro;
        failed = drone->type->spawn(drone) != 1;
        if (failed)
            MOBY_DestroyMoby__FP4MobybN21(drone, 1, 1, 1);
        else
            DroneSpawner_DrawSpawnEffect__FP4Moby(self);
    }
}

void DroneSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    DroneSpawnerState *state = self->state;
    DroneSpawnerParams *params = self->params;

    if (state->bomb != 0) {
        if (state->bomb->mode == 1)
            state->bomb->timer = 1.0e30f;
        Vec3Add(POS(state->bomb), &state->pull);
        if (FlatDistanceSquared(POS(self), POS(state->bomb)) <= 0.64f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->bombTrigger, POS(state->bomb))) {
            state->bomb->timer = 0.0f;
            state->bomb = 0;
            self->mode = 0;
        } else if (!(state->bomb->flags & 1)) {
            state->bomb = 0;
            self->mode = 0;
        }
    } else {
        MobyType *type = MOBY_GetType__FUi(0x29E37190);
        Moby *bombs = type->mobys;
        unsigned int count = type->count;
        unsigned int i;

        for (i = 0; i < count; i++) {
            if ((bombs[i].flags & 1)
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->bombTrigger, POS(&bombs[i]))) {
                state->bomb = &bombs[i];
                CuffLinkBomb_ForceDelayed__FP4Moby(&bombs[i]);
                self->mode = 1;
            }
        }
    }

    if (state->glowTime > 0.0f) {
        state->glowTime -= dt;
        DrawGlow(self);
    }

    if (!MOBY_GetEnemyCanUpdate__Fv())
        return;
    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->playerTrigger, &g_pActivePlayer->pos))
        return;
    if (params->needsAlert && !Alert_CheckAlerted__FP4MobyP4VEC3(params->alert, 0))
        return;
    Alert_SetAlerted__FP4MobyPC4VEC3(params->alert, ENEMYTARGET_GetTargetPos__FUi(0));

    state->scrapTime -= dt;
    if (state->scrapTime <= 0.0f) {
        DroneScraps_SetOwner__FP4MobyT0P4VEC3(THROW_SCRAP(&params->scrapOrigin->matrix), self,
                                              &state->pull);
        state->scrapTime = 1.0f;
    }

    if (state->readyCount >= 6 && params->maxDrones > CountDrones(params->controller)) {
        SpawnDrone(self, params);
        state->readyCount = 0;
    }
}
