/* CLANK_SetMoby__FP6PLAYERP4Moby -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the Clank player to its moby: sets up the player, the joint manipulators,
 * the memory of both state machines and the height spring. Always returns 1.
 */

typedef struct ANIM_Manipulator {
    char pad_00[8];
    float blendRate;                /* 0x08 */
    char pad_0C[0x28];
} ANIM_Manipulator;

typedef struct ANIM_Mixer ANIM_Mixer;
typedef struct Moby Moby;

struct ANIM_Mixer {
    char pad_00[0xB4];
    void (*jointCallback)(Moby *moby); /* 0xB4 */
};

typedef struct MobyClass {
    char pad_00[0x1C];
    int stateSize;                  /* 0x1C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[4];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[0xC];
    unsigned int state;             /* 0x58, address of the state memory */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct IKLEG_State {
    char pad_00[0x18C];
} IKLEG_State;

typedef struct SPRING_F {
    float value;                    /* 0x00 */
    float target;                   /* 0x04 */
    char pad_08[0x10];
} SPRING_F;

typedef struct AnimTranslator {
    char pad_00[0x10];
} AnimTranslator;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x1A0];
    ANIM_Manipulator torso;         /* 0x404 */
    char pad_438[0x24];
    ANIM_Manipulator head;          /* 0x45C */
    ANIM_Manipulator arm;           /* 0x490 */
    char pad_4C4[0x78];
    SPRING_F spring;                /* 0x53C */
    char pad_554[0x224];
    IKLEG_State leg[2];             /* 0x778 */
    char pad_A90[0x24];
    StateMachine states;            /* 0xAB4 */
    char pad_AC8[0x278];
    StateMachine armStates;         /* 0xD40 */
    char pad_D54[0x3C4];
    ANIM_Manipulator strafe;        /* 0x1118 */
    char pad_114C[8];
    AnimTranslator translator;      /* 0x1154 */
} PLAYER;

typedef struct PlayerHolder {
    PLAYER *player;                 /* 0x00 */
} PlayerHolder;

typedef struct PLR_VTABLE PLR_VTABLE;

#define ALIGN4(address) (((address) + 3) & 0xFFFFFFFC)

extern PLR_VTABLE D_L01_002AAC28;
extern PlayerHolder g_pClankPlayer;
extern unsigned char g_moby_firstInit;
extern int D_L01_0026B3C4;
extern int D_L01_0026B3C8;

extern void PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(PLAYER *self, const PLR_VTABLE *vtable, Moby *moby);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, PLAYER *owner);
extern void SECANIM_InitRightArmSecAnim__FP6PLAYERUi(PLAYER *self, unsigned int bone);
extern void AnimTranslator_Init__FP14AnimTranslatori(AnimTranslator *translator, int bone);
extern void IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(IKLEG_State *leg, ANIM_Mixer *mixer);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *manipulator);
extern void CLANK_StrafeJointMod_Callback__FP4Moby(Moby *moby);
extern void CLANK_FirstInit__FP6PLAYER(PLAYER *self);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *memory, int size);
extern void PLAYER_ActivateIfContinePoint__FP6PLAYER(PLAYER *self);
extern void GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(SPRING_F *spring, float target, float time, float damping, float limit);

int CLANK_SetMoby__FP6PLAYERP4Moby(PLAYER *self, Moby *moby)
{
    ANIM_Manipulator *torso = &self->torso;
    ANIM_Manipulator *head = &self->head;
    ANIM_Manipulator *arm = &self->arm;
    ANIM_Manipulator *strafe = &self->strafe;
    unsigned int memory;

    PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(self, &D_L01_002AAC28, moby);
    MOBY_SetOwner__FP4MobyP6PLAYER(moby, self);
    self->moby = moby;
    SECANIM_InitRightArmSecAnim__FP6PLAYERUi(self, 0x34);
    AnimTranslator_Init__FP14AnimTranslatori(&self->translator, 7);
    g_pClankPlayer.player = self;

    IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(&self->leg[0], self->moby->mixer);
    IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(&self->leg[1], self->moby->mixer);

    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(torso, 4, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, torso);
    self->torso.blendRate = 0.001f;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(head, 0x1F, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, head);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(arm, 0x29, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, arm);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(strafe, 7, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, strafe);
    moby->mixer->jointCallback = CLANK_StrafeJointMod_Callback__FP4Moby;

    if (g_moby_firstInit)
        CLANK_FirstInit__FP6PLAYER(self);

    memory = ALIGN4(moby->state + moby->type->info->stateSize);
    Setup__12StateMachinePvi(&self->states, (void *)memory, D_L01_0026B3C4);
    memory = ALIGN4(memory + D_L01_0026B3C4);
    Setup__12StateMachinePvi(&self->armStates, (void *)memory, D_L01_0026B3C8);

    PLAYER_ActivateIfContinePoint__FP6PLAYER(self);
    self->moby->flags |= 0x40000;
    self->spring.target = 0.0f;
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->spring, self->spring.target, 0.3f, 0.2f, 100000.0f);
    return 1;
}
