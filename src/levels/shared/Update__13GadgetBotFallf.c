/* Update__13GadgetBotFallf -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the bot fall: it is steered by the player or its chase, sinks faster and faster,
 * slides off steep floors and lands on flat ones. A place without a floor below is refused.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    unsigned short attributes;      /* 0x0C */
    char pad_0E[0xA];
} WorldGridTransientLink;

typedef struct BotState {
    int field_00;                   /* 0x000 */
    WorldGridTransientLink link;    /* 0x004 */
    char pad_01C[0x1EC];
    unsigned int chaseIndex;        /* 0x208 */
} BotState;

typedef struct BotParams {
    char pad_00[0x1C];
    float speed;                    /* 0x1C */
    char pad_20[0x14];
    Moby *controller;               /* 0x34 */
} BotParams;

typedef struct ChaseSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} ChaseSlot;

typedef struct ControllerState {
    ChaseSlot slots[1];             /* 0x00 */
} ControllerState;

typedef struct FallData {
    float speed;                    /* 0x00 */
} FallData;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    char pad_0E[2];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct State {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern const char D_L04_002CCC00[];

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart,
                                               int loop, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(Moby *moby, int a, const void *spring);
extern void GadgetBot_UpdatePlayerMovement__FP4Mobyf(Moby *moby, float speed);
extern int GadgetBot_CollideWithWorld__FP4Mobyff(Moby *moby, float radius, float height);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int index);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int index);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, VEC3 *pos,
                                                         unsigned char *moved, unsigned int flags);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *pos, float length, int mask, int ignoreMask);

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

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Slide(VEC3 *pos, const VEC3 *normal, float distance)
{
    pos->x += normal->x * distance;
    pos->z += normal->z * distance;
}

void Update__13GadgetBotFallf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    FallData *data = self->machine->data;
    BotState *state = moby->state;
    BotParams *params = moby->params;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 9) {
        VEC3 oldPos;
        CollSurfaceInfo info;
        VEC3 from;
        float distance;
        int blocked;

        Copy(&oldPos, &moby->pos);
        if (moby == D_L04_00289A14.moby) {
            GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(moby, 0, D_L04_002CCC00);
            GadgetBot_UpdatePlayerMovement__FP4Mobyf(moby, 1.5f);
        } else {
            if (!(((ControllerState *)params->controller->state)->slots[state->chaseIndex].flags & 1))
                EnemyController_StartChase__FP4MobyUi(params->controller, state->chaseIndex);
            EnemyController_UpdateChase__FP4MobyUi(params->controller, state->chaseIndex);
            GadgetBot_CollideWithWorld__FP4Mobyff(moby, 0.1f, 0.275f);
        }
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(params, &moby->pos, 0, 0);

        blocked = 0;
        state->link.attributes = GetCollisionAttributes(moby) | 0x1018;
        distance = 1000.0f;
        Copy(&from, &moby->pos);
        from.y += 0.265000015f;
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &distance, &info, &from, 1000.0f, 0x38, 0)) {
            if (distance <= 0.275f) {
                if (info.flags & 1) {
                    Slide(&moby->pos, &info.normal, 0.113908738f);
                    data->speed += 0.01f;
                    moby->pos.y -= data->speed;
                } else {
                    moby->pos.y = from.y - distance;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
                    MOBY_Moved__FP4Moby(moby);
                    return;
                }
            } else if (distance <= 1.5f) {
                data->speed += 0.01f;
                moby->pos.y -= data->speed;
            } else {
                Copy(&moby->pos, &oldPos);
                data->speed += 0.01f;
                moby->pos.y -= data->speed;
            }
        } else {
            blocked = 1;
        }
        if (blocked)
            Copy(&moby->pos, &oldPos);
    }
}
