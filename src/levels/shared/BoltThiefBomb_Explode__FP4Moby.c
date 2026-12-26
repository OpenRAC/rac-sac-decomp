/* BoltThiefBomb_Explode__FP4Moby -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up a bolt thief's bomb: shows the explosion, damages everything close by
 * without the thief that threw it reacting, and spills the bolts it carried.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct VMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    int (*func)();                          /* 0x04 */
} VMethod;

/* Content of an enemy moby. */
typedef struct EnemyContent {
    int unk_00;                             /* 0x00 */
    const VMethod *vtbl;                    /* 0x04 */
} EnemyContent;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int hash;                      /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    MobyClass *mobyClass;                   /* 0x10 */
} MobyType;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float unk_3C;                           /* 0x3C */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct BombState {
    Moby *owner;                            /* 0x00 */
} BombState;

typedef struct AttackData {
    float damage[3];                        /* 0x00 */
    int strength;                           /* 0x0C */
    int type;                               /* 0x10 */
} AttackData;

typedef struct SoundHandle {
    int unk_00;                             /* 0x00 */
} SoundHandle;

typedef struct AudioEventConfig {
    float unk_00;                           /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    unsigned int unk_10;                    /* 0x10 */
    unsigned char unk_14;                   /* 0x14 */
} AudioEventConfig;

extern int G_levelId;
extern AudioEventConfig D_L16_002B7A70;
extern SoundHandle D_L16_003B9100;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern AttackData *ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int mobyType, unsigned int attackType, unsigned int index);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int damageAmount, int type, int strength, unsigned int extra);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int e, int f);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int count);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ EnemyContent *GetEnemyContent(Moby *moby)
{
    EnemyContent *content = 0;

    if (moby->type->mobyClass->flags & 0x4000) {
        content = moby->state;
    }
    return content;
}

/* Keeps the enemy's flags that are in keep and adds those in set. */
static __inline__ void ChangeFlags(EnemyContent *content, int keep, int set)
{
    content->vtbl[2].func((char *)content + content->vtbl[2].delta, keep, set);
}

void BoltThiefBomb_Explode__FP4Moby(Moby *moby)
{
    BombState *state = moby->state;
    AttackData *attack;
    Moby *owner;
    int replay;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &moby->pos);
    attack = ENEMYSTATS_GetAttackData__FUiUiUi(0x0CAD4AF1, 0xE75263F8, G_levelId);
    replay = GLOBALVARS_IsInReplayMode__Fv();
    owner = state->owner;
    if (owner != 0 && (owner->flags & 1)) {
        ChangeFlags(GetEnemyContent(owner), ~0, 8);
    }
    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&moby->pos, 1.0f, attack->damage[replay], moby, 0x29, 1, 0xAE3E, attack->type, attack->strength, 0);
    if (owner != 0 && (owner->flags & 1)) {
        ChangeFlags(GetEnemyContent(owner), ~8, 0);
    }
    AudioEvent_Create__FffffPC4VEC3Uib(D_L16_002B7A70.unk_00, D_L16_002B7A70.unk_04, D_L16_002B7A70.unk_08, D_L16_002B7A70.unk_0C, &moby->pos, D_L16_002B7A70.unk_10, D_L16_002B7A70.unk_14);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L16_003B9100, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    if (moby->type->forms[moby->form].hash != 0x0D0D765D) {
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui((const MATRIX4 *)moby, 10);
    }
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
