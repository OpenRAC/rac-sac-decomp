/* GadgetBot_UpdatePlayerSwitching__FP8MobyType -- 728 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Hands the control of the player to the next available gadget bot when the
 * switch button is pressed or a switch was requested, then moves the state
 * machines of both bots, the camera and the health display over to it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct State;

typedef struct VEntry {
    short delta;
    short index;
    int (*func)(void *self);
} VEntry;

typedef struct StateVTable {
    char pad_00[0x58];
    VEntry getPlayerExitState;      /* 0x58 */
    VEntry getPlayerEnterState;     /* 0x60 */
    VEntry playerCanEnter;          /* 0x68 */
    VEntry playerCanLeave;          /* 0x70 */
} StateVTable;

typedef struct State {
    char pad_00[8];
    StateVTable *vtbl;              /* 0x08 */
} State;

typedef struct StateMachine {
    int field_00;
    State *active;                  /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct GadgetBotData {
    char pad_00[0x24];
    StateMachine botMachine;        /* 0x24 */
    StateMachine playerMachine;     /* 0x38 */
} GadgetBotData;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GadgetBotData *data;            /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

typedef struct GBP_PlayerData {
    char pad_00[0x68];
    float cameraHeight;             /* 0x68 */
} GBP_PlayerData;

extern Moby *D_L04_00289A14;            /* the bot under the player's control */
extern float D_L04_00289A18;            /* time since the last switch */
extern unsigned char D_L04_00289A1C;    /* a switch was requested */
extern GBP_PlayerData D_L04_003D2638;
extern char G_MobyFlash_DefaultParams[];

extern int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int GadgetBot_IsDead__FP4Moby(Moby *bot);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const void *params, int restart);
extern void GadgetBot_ResetPlayerData__FP14GBP_PlayerDataP4Moby(GBP_PlayerData *data, Moby *bot);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int flag, float blend, void *inst);
extern void HUD_ShowHealth__Fi(int frames);

#define VCALL(obj, method) ((obj)->vtbl->method.func((char *)(obj) + (obj)->vtbl->method.delta))

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float k)
{
    v->x += dir->x * k;
    v->y += dir->y * k;
    v->z += dir->z * k;
}

void GadgetBot_UpdatePlayerSwitching__FP8MobyType(MobyType *type)
{
    Moby *previous;
    Moby *bot;
    GadgetBotData *data;
    StateMachine *machine;
    State *next;
    unsigned int i;
    VEC3 target;

    if (D_L04_00289A14 == 0 || D_L04_00289A14->data->playerMachine.active == 0)
        return;

    D_L04_00289A18 += 1.0f / 25.0f;
    if (D_L04_00289A18 >= 0.1f) {
        if ((((CONTROLLER_GetButtonsPressed__FUi(2) >> 7) & 1) && type->count > 1) || D_L04_00289A1C) {
            D_L04_00289A1C = 0;
            previous = D_L04_00289A14;
            bot = previous;
            for (i = 0; i < type->count; i++) {
                bot++;
                if (bot == &type->mobys[type->count])
                    bot = type->mobys;
                if (bot == D_L04_00289A14)
                    break;
                if ((bot->flags & 1) && !GadgetBot_IsDead__FP4Moby(bot)) {
                    data = previous->data;
                    if (VCALL(bot->data->botMachine.active, playerCanEnter)
                        && VCALL(data->playerMachine.active, playerCanLeave)) {
                        D_L04_00289A14 = bot;
                        break;
                    }
                }
            }
            CONTROLLER_SetActiveContext__FUi(2);

            if (D_L04_00289A14 != previous) {
                MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(D_L04_00289A14, 0xFF00FF00, G_MobyFlash_DefaultParams, 0);
                GadgetBot_ResetPlayerData__FP14GBP_PlayerDataP4Moby(&D_L04_003D2638, D_L04_00289A14);
                machine = &D_L04_00289A14->data->playerMachine;
                next = (State *)VCALL(D_L04_00289A14->data->botMachine.active, getPlayerEnterState);
                if (next != 0)
                    SetActiveState__12StateMachineP5State(machine, next);
                machine = &previous->data->botMachine;
                next = (State *)VCALL(previous->data->playerMachine.active, getPlayerExitState);
                if (next != 0)
                    SetActiveState__12StateMachineP5State(machine, next);

                CopyVec3(&target, (VEC3 *)&D_L04_00289A14->pos);
                AddScaled(&target, (VEC3 *)&D_L04_00289A14->up, D_L04_003D2638.cameraHeight);
                CAMDRIVER_SetTargetFacing__FPC4VEC3((VEC3 *)&D_L04_00289A14->forward);
                CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target, 1, 0.0f, 0);
                HUD_ShowHealth__Fi(75);
            }
        }
    }
}
