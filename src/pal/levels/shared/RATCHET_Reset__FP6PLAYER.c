/* RATCHET_Reset__FP6PLAYER -- 1052 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts Ratchet back into his starting state: idle timers, tuning values, special
 * moves, weapon, leg parameters and animation. The leg parameters are filled in twice and
 * never used; the retail code performs both sets of stores and calls as well.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct AnimClass {
    char pad_00[0x38];
    short delta;                    /* 0x38 */
    short index;
    void (*setTime)(void *self, float time);    /* 0x3C */
} AnimClass;

typedef struct AnimObject {
    char pad_00[0x24];
    AnimClass *vtable;              /* 0x24 */
} AnimObject;

typedef struct Sub {
    AnimObject *anim;               /* 0x00 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                       /* 0x48 */
} Moby;

typedef struct IKLEG_Params {
    int side;                       /* 0x00 */
    unsigned int hipJoint;          /* 0x04 */
    unsigned int kneeJoint;         /* 0x08 */
    unsigned int ankleJoint;        /* 0x0C */
    VEC3 hipAxis;                   /* 0x10 */
    VEC3 kneeAxis;                  /* 0x1C */
    VEC3 ankleAxis;                 /* 0x28 */
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    VEC3 footAxis;                  /* 0x4C */
} IKLEG_Params;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x44];
    float idleTimer;                /* 0x2A8 */
    int idlePhase;                  /* 0x2AC */
    float idleCooldown;             /* 0x2B0 */
    float field_2B4;                /* 0x2B4 */
    int field_2B8;                  /* 0x2B8 */
    int field_2BC;                  /* 0x2BC */
    int field_2C0;                  /* 0x2C0 */
    int field_2C4;                  /* 0x2C4 */
    char pad_2C8[0x7C8];
    unsigned char adjustHeight;     /* 0xA90 */
    char pad_A91[0x1F];
    const void *field_AB0;          /* 0xAB0 */
    short state;                    /* 0xAB4 */
    short nextState;                /* 0xAB6 */
    short field_AB8;                /* 0xAB8 */
    short field_ABA;                /* 0xABA */
    float field_ABC;                /* 0xABC */
    float field_AC0;                /* 0xAC0 */
    float field_AC4;                /* 0xAC4 */
    float field_AC8;                /* 0xAC8 */
    float field_ACC;                /* 0xACC */
    float field_AD0;                /* 0xAD0 */
    char pad_AD4[0xC];
    int field_AE0;                  /* 0xAE0 */
    float field_AE4;                /* 0xAE4 */
    char pad_AE8[8];
    int field_AF0;                  /* 0xAF0 */
    char pad_AF4[0xC];
    int field_B00;                  /* 0xB00 */
    char pad_B04[4];
    int field_B08;                  /* 0xB08 */
    char pad_B0C[0x80];
    int field_B8C;                  /* 0xB8C */
    Moby *clankPack;                /* 0xB90 */
    Moby *heliPack;                 /* 0xB94 */
    Moby *shield;                   /* 0xB98 */
    char pad_B9C[4];
    MATRIX4 matrix_BA0;             /* 0xBA0 */
} PLAYER;

extern const MATRIX4 g_identityMatrix;
extern const char D_L03_002D7E78[];
extern int rand(void);
extern void BOLTCRANK_InitStructure__FP7RATCHET(PLAYER *self);
extern void ZIPLINE_InitOnce__FP7RATCHET(PLAYER *self);
extern void LEDGEGRAB_InitOnce__FP7RATCHET(PLAYER *self);
extern void SLIDE_InitOnce__FP7RATCHET(PLAYER *self);
extern void GRINDRAIL_InitOnce__FP7RATCHET(PLAYER *self);
extern void WEAPON_Reset__FP6PLAYER(PLAYER *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void VEC_SetVec3__FP4VEC3fff(VEC3 *v, float x, float y, float z);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

static __inline__ float RandomRange(float min, float range)
{
    return rand() * 4.65661287e-10f * range + min;
}

void RATCHET_Reset__FP6PLAYER(PLAYER *self)
{
    IKLEG_Params leg;
    AnimObject *anim;

    self->state = 0;
    self->nextState = -1;
    self->field_AB8 = 0;
    self->idleTimer = RandomRange(300.0f * (1.0f / 25.0f), 420.0f * (1.0f / 25.0f));
    self->field_2B4 = RandomRange(300.0f * (1.0f / 25.0f), 420.0f * (1.0f / 25.0f));
    self->field_2B8 = 0x4A;
    self->idlePhase = 2;
    self->idleCooldown = 720.0f * (1.0f / 25.0f);
    self->field_2BC = 0;
    self->field_2C0 = 0;
    self->field_2C4 = 0;
    self->field_B08 = 0;
    self->field_AE4 = 0.0f;
    self->field_AE0 = 0;
    self->field_AF0 = 0;
    self->field_B00 = 0;
    self->field_ACC = -0.012f;
    self->field_AD0 = -0.002f;
    self->field_ABC = 0.17f;
    self->field_AC0 = 0.08f;
    self->field_AC4 = 0.3f;
    self->field_AC8 = 0.03f;
    BOLTCRANK_InitStructure__FP7RATCHET(self);
    ZIPLINE_InitOnce__FP7RATCHET(self);
    LEDGEGRAB_InitOnce__FP7RATCHET(self);
    SLIDE_InitOnce__FP7RATCHET(self);
    GRINDRAIL_InitOnce__FP7RATCHET(self);
    self->matrix_BA0 = g_identityMatrix;
    WEAPON_Reset__FP6PLAYER(self);
    if (self->shield != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->shield, 1, 1, 1);
        self->shield = 0;
    }

    leg.field_44 = -50.0f;
    leg.field_48 = -10.0f;
    leg.side = 0x67;
    leg.hipJoint = 0x63;
    leg.kneeJoint = 0x66;
    leg.ankleJoint = 0x67;
    leg.field_34 = 2.0f;
    leg.field_38 = 0.0f;
    leg.field_3C = 0.75f;
    leg.field_40 = -0.3f;
    VEC_SetVec3__FP4VEC3fff(&leg.hipAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&leg.kneeAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&leg.ankleAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&leg.footAxis, 1.0f, 0.0f, 0.0f);

    leg.field_44 = -50.0f;
    leg.field_48 = -10.0f;
    leg.side = 0x60;
    leg.hipJoint = 0x5C;
    leg.kneeJoint = 0x5D;
    leg.ankleJoint = 0x5E;
    leg.field_34 = 2.0f;
    leg.field_38 = 0.0f;
    leg.field_3C = 0.75f;
    leg.field_40 = -0.3f;
    VEC_SetVec3__FP4VEC3fff(&leg.hipAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&leg.kneeAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&leg.ankleAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&leg.footAxis, 1.0f, 0.0f, 0.0f);

    self->adjustHeight = 0;
    self->clankPack = 0;
    self->heliPack = 0;
    self->field_B8C = 0;
    self->field_AB0 = D_L03_002D7E78;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.125f, 0, 1, 0.0f);
    anim = self->moby->sub->anim;
    anim->vtable->setTime((char *)anim + anim->vtable->delta, 0.0f);
}
