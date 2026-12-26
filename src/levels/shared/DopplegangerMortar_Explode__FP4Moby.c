/* DopplegangerMortar_Explode__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the mortar shell up: effect, damage around it, sound, a noise that
 * enemies can hear, and removal of the shell.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct AttackData {
    float damage[3];                /* 0x00 */
    int strength;                   /* 0x0C */
    int type;                       /* 0x10 */
} AttackData;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct AudioEventConfig {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;
    unsigned char field_14;
} AudioEventConfig;

extern int G_levelId;
extern SOUND_ASSET_HANDLE D_L19_003BB518;
extern AudioEventConfig D_L19_002BA850;
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern AttackData *ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int mobyType, unsigned int attackType, unsigned int index);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos,
    float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags,
    unsigned int damageAmount, int type, int strength, unsigned int extra);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume,
    float pitch, int b, float dist, unsigned char c, int d);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int e, int f);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CreateAudioEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->field_00, config->field_04, config->field_08, config->field_0C,
        pos, config->field_10, config->field_14);
}

void DopplegangerMortar_Explode__FP4Moby(Moby *self)
{
    float radius;
    AttackData *attack;
    float damage;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &self->pos);
    radius = 1.0f;
    attack = ENEMYSTATS_GetAttackData__FUiUiUi(0xDFFC9975, 0x738D7A51, G_levelId);
    damage = attack->damage[GLOBALVARS_IsInReplayMode__Fv()];
    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&self->pos, radius,
        damage, self, 0x29, 1, 0xAE3E, attack->type, attack->strength, 0);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BB518, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    CreateAudioEvent(&D_L19_002BA850, &self->pos);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
