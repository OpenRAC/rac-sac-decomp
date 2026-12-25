/* Begin__15GadgetBotAttack -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack animation. A helmet carried by the bot is launched along
 * the bot's facing direction, or back and upwards when a wall is right in front
 * of it. The player's bot also gets a faster animation, gives command 3 to the
 * bots, and has its movement data set to its facing direction and no velocity.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 fwd;                       /* 0x20 */
    float unk_2C;                   /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    struct GadgetBotContent *content; /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct BotCollision {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} BotCollision;

typedef struct GadgetBotContent {
    int unk_00;                     /* 0x00 */
    BotCollision coll;              /* 0x04 */
    char pad_12[0x20E];
    Moby *helm;                     /* 0x220 */
} GadgetBotContent;

typedef struct StateData {
    char pad_00[0x20];
    int unk_20;                     /* 0x20 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotAttack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotAttack;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    float unk_0C;                   /* 0x0C */
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    int unk_18[2];                  /* 0x18 */
} CollSurfaceInfo;

typedef struct PlayerMove {
    VEC3 facing;                    /* 0x00 */
    VEC3 heading;                   /* 0x0C */
    VEC3 velocity;                  /* 0x18 */
    char pad_24[0xC];
    float unk_30;                   /* 0x30 */
    float unk_34;                   /* 0x34 */
    float unk_38;                   /* 0x38 */
} PlayerMove;

extern Moby *D_L04_00289A14;
extern PlayerMove D_L04_003D2638;
extern const VEC3 G_UpVector;
extern VEC3 g_zeroVec3;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern void GadgetBotHelm_Launch__FP4MobyfPC4VEC3(Moby *helm, float speed, const VEC3 *dir);
extern void GadgetBot_SetCurrentPlayerCommand__FUiUibT2(unsigned int command, unsigned int arg, int a, int b);

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void SetIgnoreHelm(BotCollision *coll)
{
    coll->flags |= 8;
}

static __inline__ void ClearIgnoreHelm(BotCollision *coll)
{
    coll->flags &= ~8;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367432e-07f)) {
        float inv = 1.0f / Sqrt(lenSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void SetAnimSpeed(MobyAnim *anim, float speed)
{
    anim->speed = speed;
}

void Begin__15GadgetBotAttack(GadgetBotAttack *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    StateData *data = machine->data;
    GadgetBotContent *content = moby->content;

    if (moby == D_L04_00289A14)
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 1, 1, 0.16666667f);
    else
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    SetAnimSpeed(moby->anim, 1.0f);
    data->unk_20 = 0;

    if (content->helm) {
        VEC3 dir;
        CollSurfaceInfo info;
        float distance;

        SetIgnoreHelm(&content->coll);
        CopyVec3(&dir, &moby->fwd);
        distance = 1000.0f;
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &content->helm->pos, &moby->fwd, 1.0f, 0x828, 0, 0, 0)) {
            SetVec3(&dir, -dir.x, -dir.y, -dir.z);
            AddScaled(&dir, &dir, &G_UpVector, 2.0f);
            Normalize(&dir);
        }
        ClearIgnoreHelm(&content->coll);
        GadgetBotHelm_Launch__FP4MobyfPC4VEC3(content->helm, 0.15f, &dir);
        content->helm = 0;
        moby->drawFlags &= ~0x10;
    }

    if (moby == D_L04_00289A14) {
        SetAnimSpeed(moby->anim, 1.6f);
        GadgetBot_SetCurrentPlayerCommand__FUiUibT2(3, 1, 1, 0);
        CopyVec3(&D_L04_003D2638.heading, &moby->fwd);
        CopyVec3(&D_L04_003D2638.facing, &moby->fwd);
        CopyVec3(&D_L04_003D2638.velocity, &g_zeroVec3);
        D_L04_003D2638.unk_30 = 0.0f;
        D_L04_003D2638.unk_34 = 0.0f;
        D_L04_003D2638.unk_38 = 0.0f;
    }
}
