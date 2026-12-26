/* Update__21GadgetBotControlStackf -- 1076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a stack of gadget bots as one body under the control of the player:
 * the lowest bot walks, the whole stack is stopped by what its top runs into,
 * and the bots above are put back on their places.
 *
 * The position of the lowest bot before its move is saved and never read; the original
 * code stores that copy too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct MobyForm {
    char pad_00[0xC];
    void *solidMesh;                /* 0x0C */
    void *blocksPlayer;             /* 0x10 */
    void *blocksCamera;             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct GadgetBotData {
    char pad_00[0x10];
    unsigned short attributes;      /* 0x10 */
} GadgetBotData;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    GadgetBotData *data;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct BotStack {
    Moby *bots[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char active;           /* 0x21 */
} BotStack;

typedef struct GBP_PlayerData {
    char pad_00[0x30];
    float speed;                    /* 0x30 */
    char pad_34[0x14];
    VEC3 right;                     /* 0x48 */
    VEC3 forward;                   /* 0x54 */
    char pad_60[8];
    float cameraHeight;             /* 0x68 */
} GBP_PlayerData;

typedef struct ActiveBot {
    Moby *moby;
} ActiveBot;

typedef struct CollSurfaceInfo {
    VEC4 normal;                    /* 0x00 */
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct SpringParams SpringParams;

extern BotStack D_L04_003D26B0;
extern GBP_PlayerData D_L04_003D2638;
extern SpringParams D_L04_002CCC00;
extern ActiveBot D_L04_00289A14;        /* the bot under the player's control */

extern void GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(Moby *bot, int turn, const SpringParams *params);
extern void GadgetBot_UpdatePlayerMovement__FP4Mobyf(Moby *bot, float speed);
extern void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *bot, float speed, float minimum);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *start, float length, int mask, int flags);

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

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void CopyXZ(VEC4 *d, const VEC3 *s)
{
    d->x = s->x;
    d->z = s->z;
}

/* Height of the given number of stacked bots. */
static __inline__ float GetStackHeight(int count)
{
    return count * 0.55f;
}

/* Turns a bot the way the controlled one faces. */
static __inline__ void FaceLikeActive(Moby *bot)
{
    CopyVec3((VEC3 *)&bot->right, (VEC3 *)&D_L04_00289A14.moby->right);
    CopyVec3((VEC3 *)&bot->up, (VEC3 *)&D_L04_00289A14.moby->up);
    CopyVec3((VEC3 *)&bot->forward, (VEC3 *)&D_L04_00289A14.moby->forward);
}

void Update__21GadgetBotControlStackf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    Moby *base;
    Moby *head;
    const VEC3 *forward;
    unsigned int i;
    VEC3 previous;
    VEC3 basePrevious;
    VEC3 start;
    CollSurfaceInfo info;
    float distance;

    D_L04_003D2638.cameraHeight = -0.25f;
    for (i = 0; i < D_L04_003D26B0.count; i++) {
        Moby *bot = D_L04_003D26B0.bots[i];

        bot->data->attributes = GetCollisionAttributes(bot) | 0x1018;
    }

    CopyVec3(&previous, &D_L04_003D26B0.pos);
    GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(moby, 1, &D_L04_002CCC00);
    base = D_L04_003D26B0.bots[0];
    CopyVec3(&D_L04_003D2638.forward, (VEC3 *)&moby->forward);
    CopyVec3(&D_L04_003D2638.right, (VEC3 *)&moby->right);
    CopyVec3(&basePrevious, (VEC3 *)&base->pos);
    GadgetBot_UpdatePlayerMovement__FP4Mobyf(base, 0.25f);
    CopyVec3(&D_L04_003D26B0.pos, (VEC3 *)&base->pos);
    FaceLikeActive(base);
    MOBY_Moved__FP4Moby(base);

    CopyVec3(&start, &D_L04_003D26B0.pos);
    forward = (VEC3 *)&moby->forward;
    start.x += forward->x * (0.3f + 0.025f);
    start.z += forward->z * (0.3f + 0.025f);
    start.y += GetStackHeight(D_L04_003D26B0.count);
    distance = 0.0f;
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
            &distance, &info, &start, GetStackHeight(D_L04_003D26B0.count - 1), 0x28, 0)) {
        CopyVec3(&D_L04_003D26B0.pos, &previous);
        CopyVec3((VEC3 *)&base->pos, &previous);
        D_L04_003D2638.speed = 0.0f;
        MOBY_Moved__FP4Moby(base);
    }
    GadgetBot_UpdateRunAnim__FP4Mobyff(base, D_L04_003D2638.speed, 0.01f);

    if (D_L04_003D26B0.count != 0) {
        CopyXZ(&moby->pos, &D_L04_003D26B0.pos);
        moby->pos.y = D_L04_003D26B0.pos.y + 1.1f;
        MOBY_Moved__FP4Moby(moby);
    }

    head = D_L04_003D26B0.bots[1];
    CopyXZ(&head->pos, &D_L04_003D26B0.pos);
    head->pos.y = D_L04_003D26B0.pos.y + 0.55f;
    FaceLikeActive(head);
    MOBY_Moved__FP4Moby(head);
}
