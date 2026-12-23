/* RATCHET_SetHeroMoby__FP7RATCHETP4Moby -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the hero's moby for play: creates the Clank and heli packs, attaches the
 * joint manipulators and strafe callback, and resets the joint springs.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Sub {
    char pad_00[0x10];
    float field_10;                 /* 0x10 */
    char pad_14[0xA0];
    void (*jointCallback)();        /* 0xB4 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                       /* 0x48 */
} Moby;

typedef struct ANIM_Manipulator {
    char pad_00[8];
    float field_08;                 /* 0x08 */
    char pad_0C[0x28];
} ANIM_Manipulator;

typedef struct SPRING_F {
    float values[6];
} SPRING_F;

typedef struct RATCHET {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x192];
    unsigned char field_3F6;        /* 0x3F6 */
    char pad_3F7[0xD];
    ANIM_Manipulator manipulator_404;   /* 0x404 */
    char pad_438[0x24];
    ANIM_Manipulator manipulator_45C;   /* 0x45C */
    ANIM_Manipulator manipulator_490;   /* 0x490 */
    SPRING_F springs[7];            /* 0x4C4 */
    unsigned char field_56C;        /* 0x56C */
    char pad_56D[0x623];
    Moby *clankPack;                /* 0xB90 */
    Moby *heliPack;                 /* 0xB94 */
} RATCHET;

extern const MATRIX4 g_identityMatrix;
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *m, int n);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, RATCHET *owner);
extern void SECANIM_InitRightArmSecAnim__FP6PLAYERUi(RATCHET *self, unsigned int anim);
extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(RATCHET *self, unsigned int a,
                                                          unsigned int b, unsigned int c,
                                                          float d, float e);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *m, unsigned int bone,
                                                           unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(Sub *mixer, ANIM_Manipulator *m);
extern void GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(SPRING_F *spring, float a, float b, float c,
                                                   float d);
extern void RATCHET_StrafeJointMod_Callback__FP4Moby(Moby *moby);
extern const char D_L03_002D26B8[];     /* "ClankPack" */
extern const char D_L03_002D26C8[];     /* "Helipack" */

static __inline__ Moby *CreateByName(const char *name)
{
    return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(SIG_CalcCaseInsensitiveSignature__FPCc(name),
                                              SIG_CalcCaseInsensitiveSignature__FPCc(name),
                                              &g_identityMatrix, 0);
}

void RATCHET_SetHeroMoby__FP7RATCHETP4Moby(RATCHET *self, Moby *moby)
{
    if (self->clankPack == 0) {
        self->clankPack = CreateByName(D_L03_002D26B8);
    }
    if (self->clankPack != 0) {
        self->clankPack->sub->field_10 = 1.0f;
    }
    if (self->heliPack == 0) {
        self->heliPack = CreateByName(D_L03_002D26C8);
    }
    SECANIM_InitRightArmSecAnim__FP6PLAYERUi(self, 0x34);
    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0, 0xFFFF, 0x34, 0.0f, 0.1f);

    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->manipulator_404, 2, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->sub, &self->manipulator_404);
    self->manipulator_404.field_08 = 0.001f;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->manipulator_45C, 0x36, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->sub, &self->manipulator_45C);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->manipulator_490, 0x4A, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->sub, &self->manipulator_490);

    moby->sub->jointCallback = RATCHET_StrafeJointMod_Callback__FP4Moby;
    self->field_3F6 = 0;
    self->field_56C = 1;
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[0], 0.0f, 0.4f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[1], 0.0f, 0.4f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[2], 0.0f, 0.15f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[3], 0.0f, 0.15f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[4], 0.0f, 0.5f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[5], 0.0f, 0.3f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[6], 0.0f, 0.4f, 0.2f, 100000.0f);

    if (self->clankPack != 0) {
        MOBY_SetOwner__FP4MobyP6PLAYER(self->clankPack, self);
    }
    if (self->heliPack != 0) {
        MOBY_SetOwner__FP4MobyP6PLAYER(self->heliPack, self);
    }
}
