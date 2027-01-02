/* Update__16GadgetBotInStackf -- 1924 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * While the stack forms, flies the bot to its place above the others. In a
 * stack of two without the player on top, the lower bot then walks along the
 * chase path and turns the upper bot with it.
 */

typedef unsigned int u32;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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
    VEC4 row[4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct GadgetBotState {
    char pad_000[0x10];
    unsigned short attributes;      /* 0x010 */
    char pad_012[0x1F2];
    int request;                    /* 0x204 */
    u32 index;                      /* 0x208 */
} GadgetBotState;

typedef struct Moby {
    VEC3 side;                      /* 0x00 */
    float unk_0C;
    VEC3 up;                        /* 0x10 */
    float unk_1C;
    VEC3 forward;                   /* 0x20 */
    float unk_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    struct Navigate *navigate;      /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* One slot of the enemy controller. */
typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct Navigate {
    char pad_00[8];
    float turnAngle;                /* 0x08 */
    float turnSpeed;                /* 0x0C */
    char pad_10[8];
    void *avoids;                   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
    char pad_28[0xC];
    Moby *controller;               /* 0x34 */
} Navigate;

typedef struct NavigateParams {
    char pad_00[0x18];
    float radius;                   /* 0x18 */
} NavigateParams;

typedef struct SpringParams SpringParams;

typedef struct InStackData {
    float speed;                    /* 0x00 */
    u32 level;                      /* 0x04 */
    VEC2 startDir;                  /* 0x08 */
    float startDistance;            /* 0x10 */
    VEC2 lastPos;                   /* 0x14 */
    float fallSpeed;                /* 0x1C */
} InStackData;

typedef struct GadgetBotContext {
    char pad_00[0xC];
    InStackData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

typedef struct GadgetBotInStack {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
} GadgetBotInStack;

/* The gadget bots standing on each other and where they stand. */
typedef struct GadgetBotStackData {
    Moby *moby[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char phase;            /* 0x21 */
} GadgetBotStackData;

extern GadgetBotStackData D_L04_003D26B0;
extern Moby *D_L04_00289A14;
extern NavigateParams D_L04_002CCD18;
extern SpringParams D_L04_002CCC94;
extern float G_yClampDist;

extern float sqrtf(float x);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void GadgetBot_Moved__FP4Moby(Moby *moby);
extern int GadgetBot_CollideWithWorld__FP4Mobyff(Moby *moby, float radius, float height);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern Moby *GadgetBot_IsPlayerInWheel__Fv(void);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, u32 index);
extern void EnemyController_UpdateChase__FP4MobyUi(Moby *controller, u32 index);
extern void EnemyController_GetChasePos__FP4MobyUiP4VEC2(Moby *controller, u32 index, VEC2 *pos);
extern void *GadgetBotController_GetNavAvoids__Fv(void);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, u32 flags, float yClamp);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *angle, float *speed, const VEC3 *dir, const SpringParams *params);
extern void GadgetBot_DisableCollision__FP4Moby(Moby *moby);
extern void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *moby, float distance, float threshold);
extern int GadgetBot_SmoothClampToFloor__FP4MobyPfT1(Moby *moby, float *fallSpeed, float *floorY);

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub(VEC3 *d, const VEC3 *a, const VEC3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *d, const VEC3 *v, float scale)
{
    d->x += v->x * scale;
    d->y += v->y * scale;
    d->z += v->z * scale;
}

static __inline__ void LerpXZ(VEC3 *d, const VEC3 *from, const VEC2 *to, float t)
{
    d->x = (to->x - from->x) * t + from->x;
    d->z = (to->y - from->z) * t + from->z;
}

/* Normalizes a vector and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void NormalizeXZ(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.53674316e-07f)) {
        float length = sqrtf(scale);

        scale = 1.0f / length;
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ void GetXZ(VEC2 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->z;
}

static __inline__ float DistanceXZ(const VEC3 *a, const VEC2 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->y;

    return sqrtf(dx * dx + dz * dz);
}

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

static __inline__ int IsChasing(const Moby *controller, u32 index)
{
    const EnemySlot *slot = controller->state;

    slot += index;
    return slot->flags & 1;
}

static __inline__ void StopTurning(Navigate *navigate)
{
    navigate->unk_1C = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->turnAngle = 0.0f;
    navigate->turnSpeed = 0.0f;
}

static __inline__ void CopyRotation(Moby *d, const Moby *s)
{
    Copy(&d->side, &s->side);
    Copy(&d->up, &s->up);
    Copy(&d->forward, &s->forward);
}

void Update__16GadgetBotInStackf(GadgetBotInStack *self, float dt)
{
    Moby *moby = self->context->moby;
    InStackData *data = self->context->data;
    GadgetBotState *state = moby->state;
    Navigate *navigate = moby->navigate;
    VEC3 pos;

    if (D_L04_003D26B0.phase == 1) {
        VEC3 dir;
        float distance;

        pos.x = D_L04_003D26B0.pos.x;
        pos.z = D_L04_003D26B0.pos.z;
        pos.y = D_L04_003D26B0.pos.y + data->level * 0.55f;
        Sub(&dir, &pos, &moby->pos);
        distance = Normalize(&dir);
        if (distance <= 0.1f) {
            data->speed = 0.0f;
            Copy(&moby->pos, &pos);
            MOBY_Moved__FP4Moby(moby);
        } else {
            float t = distance / data->startDistance;

            LerpXZ(&moby->forward, &D_L04_00289A14->forward, &data->startDir, t);
            NormalizeXZ(&moby->forward);
            moby->forward.y = 0.0f;
            moby->side.x = moby->forward.z;
            moby->side.y = 0.0f;
            moby->side.z = -moby->forward.x;

            data->speed += 15.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            if (data->speed > 5.0f * (1.0f / 25.0f))
                data->speed = 5.0f * (1.0f / 25.0f);
            if (data->speed > distance)
                data->speed = distance;
            AddScaled(&moby->pos, &dir, data->speed);
            GadgetBot_CollideWithWorld__FP4Mobyff(moby, 0.1f, 0.275f);
            state->attributes = GetCollisionAttributes(moby) | 0x1018;
            MOBY_Moved__FP4Moby(moby);
        }
    } else if (D_L04_003D26B0.phase == 2) {
        state->request = 0;
        if (D_L04_003D26B0.count == 2 && moby == D_L04_003D26B0.moby[0]
            && GadgetBot_GetPlayer__Fv() != D_L04_003D26B0.moby[1] && state->request != 1) {
            VEC2 goal;
            VEC4 goalPos;
            int moving;
            Moby *wheel;

            Copy(&pos, &moby->pos);
            wheel = GadgetBot_IsPlayerInWheel__Fv();
            if (wheel != 0) {
                goal.x = wheel->pos.x + wheel->side.x * -1.2f;
                goal.y = wheel->pos.z + wheel->side.z * -1.2f;
            } else {
                GadgetBotState *playerState = D_L04_003D26B0.moby[1]->state;

                if (!IsChasing(navigate->controller, playerState->index))
                    EnemyController_StartChase__FP4MobyUi(navigate->controller, playerState->index);
                EnemyController_UpdateChase__FP4MobyUi(navigate->controller, playerState->index);
                EnemyController_GetChasePos__FP4MobyUiP4VEC2(navigate->controller, playerState->index, &goal);
            }
            goalPos.x = goal.x;
            goalPos.z = goal.y;
            goalPos.y = moby->pos.y;
            goalPos.w = 0.0f;
            navigate->avoids = GadgetBotController_GetNavAvoids__Fv();
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, (const VEC3 *)&goalPos, 1);
            moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L04_002CCD18, 0x40, G_yClampDist);
            navigate->avoids = 0;
            if (!moving) {
                GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams((MATRIX4 *)moby, &navigate->turnAngle, &navigate->turnSpeed,
                    &GadgetBot_GetPlayer__Fv()->forward, &D_L04_002CCC94);
                StopTurning(navigate);
            }
            CopyRotation(D_L04_003D26B0.moby[1], moby);
            GadgetBot_DisableCollision__FP4Moby(D_L04_003D26B0.moby[1]);
            GadgetBot_CollideWithWorld__FP4Mobyff(moby, D_L04_002CCD18.radius + 0.1f, 0.35f);
            GadgetBot_UpdateRunAnim__FP4Mobyff(moby, DistanceXZ(&moby->pos, &data->lastPos), 0.01f);
            if (!GadgetBot_SmoothClampToFloor__FP4MobyPfT1(moby, &data->fallSpeed, 0)) {
                Copy(&D_L04_003D26B0.pos, &pos);
                Copy(&moby->pos, &D_L04_003D26B0.pos);
                GadgetBot_Moved__FP4Moby(moby);
            } else {
                Copy(&D_L04_003D26B0.pos, &moby->pos);
            }
            GetXZ(&data->lastPos, &moby->pos);
        } else if (moby == D_L04_003D26B0.moby[1]) {
            state->attributes = GetCollisionAttributes(moby) | 0x1018;
        }
    }
}
