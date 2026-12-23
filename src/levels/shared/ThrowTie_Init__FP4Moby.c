/* ThrowTie_Init__FP4Moby -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a thrown tie: its two aiming reticles, the cleared flight state, the joint
 * manipulators of the blades and the blades that are visible at the start.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER PLAYER;
struct Moby;

typedef struct ANIM_Manipulator {
    unsigned char enabled;          /* 0x00 */
    char pad_01[0x33];
} ANIM_Manipulator;

typedef struct ANIM_Mixer {
    char pad_00[0xB4];
    void (*modifyJoints)(struct Moby *moby); /* 0xB4 */
} ANIM_Mixer;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct ThrowTieContent {
    PLAYER *owner;                  /* 0x000 */
    char pad_004[0x38];
    ANIM_Manipulator bladeJoints[3]; /* 0x03C */
    ANIM_Manipulator rootJoint;     /* 0x0D8 */
    int unk_10C;                    /* 0x10C */
    VEC3 unk_110;                   /* 0x110 */
    VEC3 unk_11C;                   /* 0x11C */
    VEC3 unk_128;                   /* 0x128 */
    VEC3 unk_134;                   /* 0x134 */
    VEC3 unk_140;                   /* 0x140 */
    char pad_14C[0x0C];
    int unk_158;                    /* 0x158 */
    struct Moby *targets[5];        /* 0x15C */
    int targetCount;                /* 0x170 */
    Reticle reticle;                /* 0x174 */
    Reticle lockReticle;            /* 0x19C */
    int unk_1C4;                    /* 0x1C4 */
    char pad_1C8[0x04];
    int unk_1CC;                    /* 0x1CC */
    int unk_1D0;                    /* 0x1D0 */
    int unk_1D4;                    /* 0x1D4 */
    unsigned char unk_1D8;          /* 0x1D8 */
    unsigned char unk_1D9;          /* 0x1D9 */
    char pad_1DA;
    unsigned char unk_1DB;          /* 0x1DB */
    unsigned char unk_1DC;          /* 0x1DC */
    unsigned char unk_1DD;          /* 0x1DD */
    unsigned char unk_1DE;          /* 0x1DE */
    char pad_1DF;
    unsigned char unk_1E0;          /* 0x1E0 */
} ThrowTieContent;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                   /* 0x10 */
    char pad_1C[0x04];
    VEC3 up;                        /* 0x20 */
    char pad_2C[0x1C];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[0x0C];
    ThrowTieContent *content;       /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x0C];
    unsigned short groupMask;       /* 0x74 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern char g_reticleDefaultParams[];
extern const VEC3 g_zeroVec3;
extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern unsigned int D_L01_002AE498[3];  /* blade joint numbers */

extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void ThrowTie_ModifyJointsCallback__FP4Moby(Moby *self);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *reticle, int type,
                                                                       unsigned int first,
                                                                       unsigned int second,
                                                                       const void *params);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
                                                           unsigned int joint, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer,
                                                                   ANIM_Manipulator *manipulator);
extern void ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(ThrowTieContent *content,
                                                                     int blade, int show);
extern unsigned char *GADGET_GetData__FUi(unsigned int gadget);

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

int ThrowTie_Init__FP4Moby(Moby *self)
{
    ThrowTieContent *content = self->content;
    unsigned int i;
    unsigned int blade;

    WEAPON_GetGroupMask__FRUsUii(&self->groupMask, 11, -1);
    content->owner = g_pActivePlayer;
    self->mixer->modifyJoints = ThrowTie_ModifyJointsCallback__FP4Moby;
    self->flags |= 0x40000;
    content->unk_10C = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&content->reticle, 0, 25, 26,
                                                               g_reticleDefaultParams);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&content->lockReticle, 5, 25, 26,
                                                               g_reticleDefaultParams);
    CopyVector(&content->unk_110, &g_zeroVec3);
    CopyVector(&content->unk_128, &g_zeroVec3);
    CopyVector(&content->unk_11C, &g_zeroVec3);
    CopyVector(&content->unk_134, &g_zeroVec3);
    CopyVector(&content->unk_140, &g_zeroVec3);
    content->unk_158 = 0;
    content->targetCount = 0;
    content->unk_1C4 = 0;
    content->unk_1D4 = 0;
    content->unk_1CC = 0;
    content->unk_1D0 = 0;
    content->unk_1D8 = 0;
    content->unk_1D9 = 0;
    content->unk_1DB = 0;
    content->unk_1DC = 0;
    content->unk_1DD = 0;
    content->unk_1DE = 0;
    for (i = 0; i < 5; i++) {
        content->targets[i] = 0;
    }
    for (blade = 0; blade < 3; blade++) {
        ANIM_Manipulator *joint = &content->bladeJoints[blade];

        ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(joint, D_L01_002AE498[blade], 0);
        ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, joint);
        joint->enabled = 0;
    }
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->rootJoint, 0, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->rootJoint);
    CopyVector(&self->up, &G_UpVector);
    CopyVector(&self->forward, &G_AtVector);
    ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 2, 0);
    ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 0, 1);
    ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 1, 1);
    content->unk_1E0 = GADGET_GetData__FUi(11)[0x5C];
    return 1;
}
