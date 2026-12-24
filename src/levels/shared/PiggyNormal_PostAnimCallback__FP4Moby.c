/* PiggyNormal_PostAnimCallback__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a cloud burst out of every bone of a pig on the first frame after its appearance,
 * then hands the call on to the state machine and to the status effects.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

/* One behaviour of the pig; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int unk_0C;                     /* 0x0C */
} State;

typedef struct StateMachine {
    char pad_00[0x8C];
} StateMachine;

typedef struct ArenaIdle {
    State base;                     /* 0x00 */
    const void *config;             /* 0x10 */
} ArenaIdle;

typedef struct ArenaPlayAnim {
    State base;                     /* 0x00 */
    const void *config;             /* 0x10 */
} ArenaPlayAnim;

typedef struct EffectCallbackManager {
    void *head;                     /* 0x00 */
} EffectCallbackManager;

typedef struct PiggyNormalContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char navCollision[0x44];        /* 0x020 */
    struct Moby *parent;            /* 0x064 */
    int unk_68;                     /* 0x068 */
    int noSparkles;                 /* 0x06C */
    unsigned char disguise;         /* 0x070 */
    unsigned char changedModel;     /* 0x071 */
    unsigned char enlarged;         /* 0x072 */
    unsigned char unk_73;           /* 0x073 */
    StateMachine machine;           /* 0x074 */
    ArenaIdle idle;                 /* 0x100 */
    ArenaPlayAnim playAnim;         /* 0x114 */
    ArenaPlayAnim enter;            /* 0x128 */
    ArenaPlayAnim leave;            /* 0x13C */
    State explode;                  /* 0x150 */
    State revert;                   /* 0x160 */
    State chase;                    /* 0x170 */
    State wander;                   /* 0x180 */
    EffectCallbackManager effects;  /* 0x190 */
    char transientData[4];          /* 0x194 */
} PiggyNormalContent;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct MobyInterface;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[8];
    const struct MobyInterface *methods;    /* 0x10 */
    char pad_14[0x37];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    PiggyNormalContent *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
    char pad_74[4];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    int id;                         /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L03_003DA718;

extern unsigned int MOBY_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void PiggyNormal_PostAnimCallback__FP4Moby(Moby *self)
{
    PiggyNormalContent *content = self->state;

    if (self->mode == 0) {
        unsigned int count = MOBY_GetBoneCount__FPC4Moby(self);
        unsigned int i;

        for (i = 1; i < count; i++) {
            VEC3 pos;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, i, 1, 0);
            KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(3, &pos);
        }
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA718, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        self->mode = 1;
    }
    PostAnimCallback__12StateMachineP4Moby(&content->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
