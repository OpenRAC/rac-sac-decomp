/* GRINDRAIL_ChangeSubstates__FP7RATCHET -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the pending grind rail substate of the ratchet when it differs from the
 * current one: starts its animation and sounds and sets up the jump.
 */

typedef struct SND_Positional SND_Positional;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;             /* 0x48 */
} Moby;

typedef struct GrindrailController_SparkEmitters {
    int unk_00;
} GrindrailController_SparkEmitters;

typedef struct RATCHET {
    char pad_000[0xB0];
    float field_B0;             /* 0x0B0 */
    char pad_0B4[0x84];
    float speedTarget;          /* 0x138 */
    char pad_13C[0x124];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x150];
    Moby *wrench;               /* 0x3B4 */
    char pad_3B8[4];
    int anim;                   /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0x4C];
    int jumpPhase;              /* 0xB08 */
    char pad_B0C[0x200];
    float railSpeedX;           /* 0xD0C */
    float railSpeedY;           /* 0xD10 */
    float railSpeedZ;           /* 0xD14 */
    char pad_D18[0x10];
    float jumpHeight;           /* 0xD28 */
    float jumpSpeed;            /* 0xD2C */
    float gravity;              /* 0xD30 */
    float fallHeight;           /* 0xD34 */
    int nextSubstate;           /* 0xD38 */
    int branch;                 /* 0xD3C */
    float blendTime;            /* 0xD40 */
    char pad_D44[0x10];
    int field_D54;              /* 0xD54 */
    char pad_D58[0xC];
    SND_Positional *railSound;  /* 0xD64 */
    GrindrailController_SparkEmitters sparks; /* 0xD68 */
} RATCHET;

extern unsigned char D_L03_003DDE10;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int GRINDRAIL_TestSwitchRails__FP7RATCHET(RATCHET *self);
extern void GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(Moby *moby, int id);
extern void GrindrailController_PlaySound__FPP14SND_PositionalP4Moby17Grindrail_SoundID(SND_Positional **sound, Moby *moby, int id);
extern void GrindrailController_StopSound__FP14SND_Positional(SND_Positional *snd);
extern void GrindrailController_ResetSparkEmitters__FP33GrindrailController_SparkEmitters(GrindrailController_SparkEmitters *sparks);
extern void WrenchShared_PlaySwingSound__FP4Moby(Moby *moby);

static __inline__ void StopRailSound(RATCHET *self)
{
    if (self->railSound) {
        GrindrailController_StopSound__FP14SND_Positional(self->railSound);
        self->railSound = 0;
    }
}

void GRINDRAIL_ChangeSubstates__FP7RATCHET(RATCHET *self)
{
    if (self->substate == self->nextSubstate)
        return;

    switch (self->nextSubstate) {
    case 1:
        if (!self->railSound && !D_L03_003DDE10)
            GrindrailController_PlaySound__FPP14SND_PositionalP4Moby17Grindrail_SoundID(&self->railSound, self->moby, 0);
        GrindrailController_ResetSparkEmitters__FP33GrindrailController_SparkEmitters(&self->sparks);
        break;
    case 10:
        if (GRINDRAIL_TestSwitchRails__FP7RATCHET(self)) {
            self->nextSubstate = 2;
            self->blendTime = 60.0f;
        } else {
            self->nextSubstate = 3;
        }
        /* fall through */
    case 3:
        GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(self->moby, 1);
        self->anim = 0x45;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x45, 0.25f, 0, 1, 0.0f);
        self->moby->anim->speed = 0.8f;
        self->jumpSpeed = 0.16f;
        self->gravity = 0.0064f;
        self->jumpHeight = 0.0f;
        StopRailSound(self);
        break;
    case 2:
    case 4:
        self->gravity = 0.0064f;
        break;
    case 5:
        if (self->jumpSpeed > 0.0f)
            self->jumpPhase = 1;
        else
            self->jumpPhase = 2;
        self->gravity = 0.0064f;
        self->field_B0 = self->jumpSpeed;
        self->speedTarget = sqrtf(self->railSpeedX * self->railSpeedX + self->railSpeedZ * self->railSpeedZ);
        self->anim = 5;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 5, 0.2f, 0, 1, 0.0f);
        break;
    case 6:
        WrenchShared_PlaySwingSound__FP4Moby(self->wrench);
        self->anim = 0x46;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x46, 0.25f, 0, 1, 0.4f);
        self->moby->anim->speed = 1.5f;
        self->field_D54 = 0;
        break;
    case 7:
        GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(self->moby, 4);
        self->anim = 0x13;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x13, 0.25f, 0, 1, 0.0f);
        self->moby->anim->speed = 1.0f;
        self->gravity = 0.0064f;
        StopRailSound(self);
        break;
    case 8:
        self->anim = 0x3D;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x3D, 0.25f, 0, 1, 0.0f);
        self->moby->anim->speed = 1.0f;
        self->gravity = 0.0064f;
        StopRailSound(self);
        break;
    }
    self->substate = self->nextSubstate;
}
