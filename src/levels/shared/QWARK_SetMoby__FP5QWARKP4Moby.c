/* QWARK_SetMoby__FP5QWARKP4Moby -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the Qwark player to its moby: sets up the player, the joint manipulators
 * and the memory of both state machines. Always returns 1.
 */

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct Moby Moby;

typedef struct ANIM_Mixer {
    char pad_00[0xB4];
    void (*jointCallback)(Moby *moby); /* 0xB4 */
} ANIM_Mixer;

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
};

typedef struct IKLEG_State {
    char pad_00[0x18C];
} IKLEG_State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct QWARK {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x1A0];
    ANIM_Manipulator torso;         /* 0x404 */
    char pad_438[0x24];
    ANIM_Manipulator head;          /* 0x45C */
    ANIM_Manipulator arm;           /* 0x490 */
    char pad_4C4[0x2B4];
    IKLEG_State leg[2];             /* 0x778 */
    char pad_A90[0x28];
    StateMachine states;            /* 0xAB8 */
    char pad_ACC[0x174];
    StateMachine weaponStates;      /* 0xC40 */
} QWARK;

typedef struct PlayerHolder {
    QWARK *player;                  /* 0x00 */
} PlayerHolder;

typedef struct PLR_VTABLE PLR_VTABLE;

#define ALIGN4(address) (((address) + 3) & 0xFFFFFFFC)

extern PLR_VTABLE D_L11_002C6C48;
extern PlayerHolder D_L11_00285678;                                 /* the Qwark player */
extern unsigned char g_moby_firstInit;
extern int D_L11_0028567C;                                          /* size of the body states' memory */
extern int D_L11_00285680;                                          /* size of the weapon states' memory */

extern void PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(QWARK *self, const PLR_VTABLE *vtable, Moby *moby);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, QWARK *owner);
extern void SECANIM_InitRightArmSecAnim__FP6PLAYERUi(QWARK *self, unsigned int bone);
extern void IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(IKLEG_State *leg, ANIM_Mixer *mixer);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *manipulator);
extern void QWARK_StrafeJointMod_Callback__FP4Moby(Moby *moby);
extern void QWARK_FirstInit__FP6PLAYER(QWARK *self);
extern void QWARK_Show__FP6PLAYERb(QWARK *self, int show);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *memory, int size);
extern void PLAYER_ActivateIfContinePoint__FP6PLAYER(QWARK *self);

int QWARK_SetMoby__FP5QWARKP4Moby(QWARK *self, Moby *moby)
{
    ANIM_Manipulator *torso;
    ANIM_Manipulator *head;
    ANIM_Manipulator *arm;
    unsigned int memory;

    PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(self, &D_L11_002C6C48, moby);
    MOBY_SetOwner__FP4MobyP6PLAYER(moby, self);
    self->moby = moby;
    SECANIM_InitRightArmSecAnim__FP6PLAYERUi(self, 0x34);
    D_L11_00285678.player = self;

    if (g_moby_firstInit)
        QWARK_FirstInit__FP6PLAYER(self);

    IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(&self->leg[0], self->moby->mixer);
    IKLEG_AddManipulators__FP11IKLEG_StateP10ANIM_Mixer(&self->leg[1], self->moby->mixer);

    torso = &self->torso;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(torso, 7, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, torso);
    head = &self->head;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(head, 0x2E, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, head);
    arm = &self->arm;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(arm, 0x1E, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->moby->mixer, arm);
    moby->mixer->jointCallback = QWARK_StrafeJointMod_Callback__FP4Moby;
    QWARK_Show__FP6PLAYERb(self, 0);

    memory = ALIGN4(moby->state + moby->type->info->stateSize);
    Setup__12StateMachinePvi(&self->states, (void *)memory, D_L11_0028567C);
    memory = ALIGN4(memory + D_L11_0028567C);
    Setup__12StateMachinePvi(&self->weaponStates, (void *)memory, D_L11_00285680);

    PLAYER_ActivateIfContinePoint__FP6PLAYER(self);
    return 1;
}
