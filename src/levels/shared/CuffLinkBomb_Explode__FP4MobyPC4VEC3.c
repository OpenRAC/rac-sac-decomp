/* CuffLinkBomb_Explode__FP4MobyPC4VEC3 -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Detonates the bomb: hurts the Mobys around it, shows the explosion that fits
 * the gadget, plays its sounds and destroys the bomb.
 * The default damage mode gives the same result as modes 0 and 1; the retail code
 * keeps the two branches apart.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    void *state;                /* 0x58 */
} Moby;

typedef struct CuffLinkBombState {
    char pad_00[0x8C];
    unsigned int powerLevel;             /* 0x8C */
    float age;                  /* 0x90 */
} CuffLinkBombState;

typedef struct DamageInfo {
    int mode;                   /* 0x0 */
    float value;                /* 0x4 */
    int unk_08;                 /* 0x8 */
    int unk_0C;                 /* 0xC */
} DamageInfo;

typedef struct AudioEventConfig {
    float unk_00;               /* 0x00 */
    float unk_04;               /* 0x04 */
    float unk_08;               /* 0x08 */
    float unk_0C;               /* 0x0C */
    unsigned int flags;         /* 0x10 */
    unsigned char unk_14;       /* 0x14 */
} AudioEventConfig;

typedef struct SoundHandle {
    int bank;
    int sound;
} SoundHandle;

extern PLAYER *g_pActivePlayer;
extern DamageInfo g_weaponstats_damageInfo[];
extern AudioEventConfig D_L01_002ABB08;
extern SoundHandle D_L01_003ACD20[];

extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(const VEC3 *pos, float radius, int damageId, Moby *source, float damage, PLAYER *player, unsigned int gadget, int formFlags, int typeFlags, int ignoreFlags, const VEC3 *hitPos, unsigned char *hit);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int flags, int e);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ float GetDamage(const DamageInfo *info)
{
    float damage;

    switch (info->mode) {
    case 0:
    case 1:
        damage = info->value;
        break;
    case 2:
        damage = info->value * 0.5f;
        break;
    default:
        damage = info->value;
        break;
    }
    return damage;
}

static __inline__ int IsUpgraded(const CuffLinkBombState *state)
{
    return state->powerLevel >= 3;
}

void CuffLinkBomb_Explode__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos)
{
    CuffLinkBombState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    int damageId = state->powerLevel + 0xDA;
    float damage = GetDamage(&g_weaponstats_damageInfo[damageId]);

    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(
        &self->pos, 2.0f, damageId, self, state->age * 2.0f * damage + damage, player, 12, 0x129, 0x101, 0x36, pos, 0);
    if (!GADGET_IsTransformed__FUi(12)) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x35, &self->pos);
    } else {
        KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(12, &self->pos);
    }
    AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002ABB08.unk_00, D_L01_002ABB08.unk_04, D_L01_002ABB08.unk_08, D_L01_002ABB08.unk_0C, &self->pos, D_L01_002ABB08.flags, D_L01_002ABB08.unk_14);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACD20[IsUpgraded(state)], &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
