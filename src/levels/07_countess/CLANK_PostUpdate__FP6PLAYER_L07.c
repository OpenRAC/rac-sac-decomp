/* CLANK_PostUpdate__FP6PLAYER -- 1252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Last update step of the player as Clank in one frame: adds the movement of the
 * animation, pushes him out of the world and the camera, turns him, chooses which of his
 * gadgets are visible on the model and moves his legs onto the ground.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX3 { float m[3][4]; } MATRIX3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct StateVtbl {
    char pad_00[0x58];
    short collidesDelta;                    /* 0x58 */
    short collidesIndex;
    int (*collides)(void *self);            /* 0x5C */
} StateVtbl;

typedef struct State {
    char pad_00[8];
    const StateVtbl *vtbl;                  /* 0x08 */
    char pad_0C[0x44];
} State;

typedef struct StateMachine {
    int w00;
    State *current;                         /* 0x04 */
    char pad_08[0xF8];
    State idle;                             /* 0x100 */
    State disguised;                        /* 0x150 */
} StateMachine;

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active;                   /* 0x60 */
} AnimTranslator;

typedef struct Moby {
    char pad_00[0x64];
    int flags;                              /* 0x64 */
    char pad_68[3];
    unsigned char visible;                  /* 0x6B */
    char pad_6C[8];
    unsigned short hiddenParts;             /* 0x74 */
} Moby;

typedef struct IKLEG_State { char pad_000[0x18C]; } IKLEG_State;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x6C];
    unsigned short hiddenParts;             /* 0x0A8 */
    char pad_0AA[0x8A];
    EasedValue moveSpeed;                   /* 0x134 */
    char pad_14C[0x114];
    Moby *moby;                             /* 0x260 */
    unsigned int flags;                     /* 0x264 */
    char pad_268[4];
    int vehicle;                            /* 0x26C */
    char pad_270[0x30];
    float heightOffset;                     /* 0x2A0 */
    char pad_2A4[0xA0];
    int gadget;                             /* 0x344 */
    char pad_348[0x29];
    unsigned char gadgetInHand;             /* 0x371 */
    char pad_372[0x406];
    IKLEG_State leg[2];                     /* 0x778 */
    unsigned char adjustHeight;             /* 0xA90 */
    char pad_A91[0x23];
    StateMachine states;                    /* 0xAB4 */
    char pad_C54[0x500];
    AnimTranslator translator;              /* 0x1154 */
    char pad_11B8[0x38];
    int glowFlags;                          /* 0x11F0 */
    unsigned char showBackpack;             /* 0x11F4 */
    int timer1;                             /* 0x11F8 */
    int timer2;                             /* 0x11FC */
} PLAYER;

typedef struct GADGET_Data {
    char pad_00[0x60];
    int level;                              /* 0x60 */
} GADGET_Data;

typedef struct McpState {
    char pad_000[0x2F8];
    signed char levelId;                    /* 0x2F8 */
} McpState;

extern McpState *g_pMcpGlobals;
extern unsigned char g_player_inPrimaryUpdate;
extern unsigned int g_Clank_GlowMat;
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_ClearFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void PLAYER_CollideWithCamera__FP6PLAYERfff(PLAYER *player, float radius, float height, float margin);
extern unsigned char FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_GetPlayerCollisionBounds__FP6PLAYERPfT1(PLAYER *player, float *radius, float *height);
extern unsigned char CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern void CLANK_CollisionSphere__FP6PLAYERffii(PLAYER *player, float radius, float height, int flags, int ignored);
extern void PLAYER_UpdateOrientation__FP6PLAYER(PLAYER *player);

extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration,
    float deceleration, float maxSpeed);

extern unsigned char AnimeWoosh_IsActive__Fv(void);
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned char GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern const GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern void IKLEG_EnableManipulators__FP11IKLEG_Stateb(IKLEG_State *leg, unsigned char enable);
extern unsigned char IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(IKLEG_State *leg);
extern void VEC_TransposeMat4ToMat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void IKLEG_UpdateLeg__FP11IKLEG_StatebfP7MATRIX3(IKLEG_State *leg, unsigned char onGround, float time, MATRIX3 *m);
extern void IKLEG_AdjustHeightOffset__FP12IK2LEG_StatePff(IKLEG_State *legs, float *offset, float time);

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

/* Shows or hides one part of the model. */
static __inline__ void ShowPart(PLAYER *player, int part, unsigned char show)
{
    if (show) {
        player->hiddenParts &= ~(1 << part);
    } else {
        player->hiddenParts |= 1 << part;
    }
}

static __inline__ int State_Collides(State *state)
{
    return state->vtbl->collides((char *)state + state->vtbl->collidesDelta);
}

static __inline__ State *CurrentState(StateMachine *m) { return m->current; }

void CLANK_PostUpdate__FP6PLAYER(PLAYER *player)
{
    MATRIX3 toLocal;
    State *state;
    int level;

    if (g_player_inPrimaryUpdate && player->translator.active) {
        Add(&player->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&player->translator));
        AnimTranslator_ClearFrameTrans__FP14AnimTranslator(&player->translator);
    }
    state = CurrentState(&player->states);
    if (state != &player->states.idle) {
        PLAYER_CollideWithCamera__FP6PLAYERfff(player, 0.4f, 0.5f, 0.25f);
    }
    if (state != 0 && State_Collides(state) && player->vehicle == 0) {
        float radius, height;

        height = 0.25f;
        radius = 0.4f;
        if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
            FIRSTPERSON_GetPlayerCollisionBounds__FP6PLAYERPfT1(player, &radius, &height);
        } else if (!CLANK_IsOnGround__FP6PLAYER(player)) {
            height += 0.1f;
            radius += 0.15f;
        }
        CLANK_CollisionSphere__FP6PLAYERffii(player, radius, height, 0x868, 0x800);
        CLANK_CollisionSphere__FP6PLAYERffii(player, radius, height, 0x868, 0);
    }
    PLAYER_UpdateOrientation__FP6PLAYER(player);
    GU_AccelDescelFrameCorrect__FPffT0fff(&player->moveSpeed.value, player->moveSpeed.target, &player->moveSpeed.speed,
        player->moveSpeed.acceleration * 1.5f, player->moveSpeed.deceleration, player->moveSpeed.maxSpeed);
    level = g_pMcpGlobals->levelId;
    if (CurrentState(&player->states) != &player->states.disguised) {
        if (!(player->moby->flags & 0x40) || player->moby->visible) {
            if (level == 13 || level == 11) {
                player->glowFlags |= 1;
                if (AnimeWoosh_IsActive__Fv()) {
                    g_Clank_GlowMat = DRAW_SetMaterialLayer__FUi10DRAW_Layer(g_Clank_GlowMat, 31);
                } else {
                    g_Clank_GlowMat = DRAW_SetMaterialLayer__FUi10DRAW_Layer(g_Clank_GlowMat, 10);
                }
            }
        }
    }
    player->flags |= 0x80000000;
    if (player->timer1 > 0) {
        player->timer1--;
    }
    if (player->timer2 > 0) {
        player->timer2--;
    }
    if (g_pMcpGlobals->levelId == 11) {
        ShowPart(player, 2, GADGET_PlayerHasGadget__FUi(12));
        ShowPart(player, 3, GADGET_PlayerHasGadget__FUi(12));
        ShowPart(player, 4, GADGET_PlayerHasGadget__FUi(12));
        ShowPart(player, 6, GADGET_PlayerHasGadget__FUi(32) || GADGET_GetData__FUi(11)->level == 0);
        ShowPart(player, 7, GADGET_PlayerHasGadget__FUi(11) ^ 1);
        ShowPart(player, 1, GADGET_PlayerHasGadget__FUi(11) && (player->gadget != 11 || !player->gadgetInHand));
        ShowPart(player, 5, player->showBackpack);
        ShowPart(player, 8, GADGET_PlayerHasGadget__FUi(18) && (player->gadget != 18 || !player->gadgetInHand));
    } else {
        player->hiddenParts = 0;
    }
    if (!(player->flags & 0x40000)) {
        player->moby->hiddenParts = player->hiddenParts;
    }
    IKLEG_EnableManipulators__FP11IKLEG_Stateb(&player->leg[0], player->flags & 1);
    IKLEG_EnableManipulators__FP11IKLEG_Stateb(&player->leg[1], player->flags & 1);
    if (IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(&player->leg[0])
        || IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(&player->leg[1])) {
        VEC_TransposeMat4ToMat3__FP7MATRIX3PC7MATRIX4(&toLocal, (const MATRIX4 *)player);
        IKLEG_UpdateLeg__FP11IKLEG_StatebfP7MATRIX3(&player->leg[0], player->flags & 1, 0.016666668f, &toLocal);
        IKLEG_UpdateLeg__FP11IKLEG_StatebfP7MATRIX3(&player->leg[1], player->flags & 1, 0.016666668f, &toLocal);
        if (player->adjustHeight) {
            IKLEG_AdjustHeightOffset__FP12IK2LEG_StatePff(player->leg, &player->heightOffset, 0.016666668f);
        }
    }
}
