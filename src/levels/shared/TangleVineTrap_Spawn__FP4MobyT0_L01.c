/* TangleVineTrap_Spawn__FP4MobyT0 -- 668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a tangle vine trap on a victim, turned at random and scaled to it,
 * and gives the victim the first hit. A trap the victim lets through starts by
 * grabbing it with a sound. Returns the trap, or 0 when none could be created.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct ContentVtbl {
    char pad_00[0x28];
    short getTrapScaleDelta;        /* 0x28 */
    short getTrapScaleIndex;
    float (*getTrapScale)(void *self);  /* 0x2C */
} ContentVtbl;

/* The object behind a creature's moby. */
typedef struct Content {
    int unk_00;
    const ContentVtbl *vtbl;        /* 0x04 */
} Content;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
    char pad_14[0xC];
    int (*damage)(Moby *moby, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir,
                  Moby *source);    /* 0x20 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    void *state;                    /* 0x58 */
};

typedef struct TangleVineTrapState {
    Moby *victim;                   /* 0x00 */
    Moby *vine;                     /* 0x04 */
    unsigned int level;             /* 0x08 */
} TangleVineTrapState;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float amount;                   /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct SoundHandle {
    int bank;                       /* 0x00 */
    int id;                         /* 0x04 */
} SoundHandle;

/* The noise enemies can hear. */
typedef struct AudioEventConfig {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned int flags;             /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
} AudioEventConfig;

enum {
    TRAP_GRAB,
    TRAP_SQUEEZE
};

#define GADGET_TANGLE_VINE 13
#define PI 3.1415927f

extern DamageInfo g_weaponstats_damageInfo[];
extern SoundHandle D_L01_003B0D70[];
extern AudioEventConfig D_L01_002ADE50;

extern int rand(void);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int flag);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *dst, const MATRIX3 *src);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y, float z);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume,
    float pitch, int a, float distance, unsigned char b, int c);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int flags,
    int e);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return RandomFloat() * range + min;
}

static __inline__ Content *GetContent(const Moby *moby)
{
    Content *content = 0;

    if (moby->type->info->flags & 0x4000)
        content = moby->state;
    return content;
}

static __inline__ float GetTrapScale(Content *content)
{
    return content->vtbl->getTrapScale((char *)content + content->vtbl->getTrapScaleDelta);
}

static __inline__ int DamageWithWeapon(Moby *target, int index, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float amount;

    type = target->type;
    if (type->damage == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 2:
        amount = info->amount * 0.5f;
        break;
    case 0:
    case 1:
    default:
        amount = info->amount;
        break;
    }
    return type->damage(target, amount, info->type, info->strength, pos, dir, source);
}

/* The sound of a trap closing: the upgraded vine has its own. */
static __inline__ const SoundHandle *GetSpawnSound(int upgraded)
{
    return &D_L01_003B0D70[upgraded];
}

Moby *TangleVineTrap_Spawn__FP4MobyT0(Moby *vine, Moby *victim)
{
    Moby *trap;
    TangleVineTrapState *state;
    MATRIX3 rotation;
    float scale;
    int result;

    trap = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(
        0xF76087DE, GADGET_IsTransformed__FUi(GADGET_TANGLE_VINE) ? 0xE0EB15EA : 0xF76087DE, (MATRIX4 *)victim, 0);
    if (trap == 0)
        return 0;

    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, RandomRange(-PI, PI));
    VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3((MATRIX4 *)trap, &rotation);
    scale = GetTrapScale(GetContent(victim));
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (MATRIX4 *)trap, scale, scale, scale);

    state = trap->state;
    state->victim = victim;
    state->vine = vine;
    state->level = GADGET_GetData__FUi(GADGET_TANGLE_VINE)->level;
    MOBY_SnapMobyAnim__FP4MobyUif(trap, 0, 0.0f);
    trap->anim->speed = RandomRange(0.8f, 1.2f);

    result = DamageWithWeapon(state->victim, 0xE2, &trap->pos, 0, trap);
    if (result == 4) {
        trap->mode = TRAP_SQUEEZE;
    } else {
        trap->mode = TRAP_GRAB;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(trap, GetSpawnSound(state->level >= 3), 1.0f, 1.0f, 1,
                                                              1.0f, 0, 0);
    }
    AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002ADE50.unk_00, D_L01_002ADE50.unk_04, D_L01_002ADE50.unk_08,
                                       D_L01_002ADE50.unk_0C, &trap->pos, D_L01_002ADE50.flags, D_L01_002ADE50.unk_14);
    return trap;
}
