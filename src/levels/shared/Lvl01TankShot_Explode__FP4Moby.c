/* Lvl01TankShot_Explode__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows a tank shell up: effect, splash damage and sound. The tank that fired
 * it does not collide with the blast while the damage is dealt.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct FilterMethod {
    short thisOffset;                 /* +0x00 */
    short index;
    int (*call)(void *self, int keep, int add); /* +0x04 */
} FilterMethod;

typedef struct EnemyContentVtbl {
    char pad_00[0x10];
    FilterMethod setCollisionFilter;  /* +0x10 */
} EnemyContentVtbl;

typedef struct EnemyContent {
    float health;                     /* +0x00 */
    const EnemyContentVtbl *vtbl;     /* +0x04 */
} EnemyContent;

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;               /* +0x3C */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                   /* +0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                         /* +0x30 */
    float unk_3C;
    MobyType *type;                   /* +0x40 */
    char pad_44[0x14];
    void *state;                      /* +0x58 */
} Moby;

typedef struct TankShotState {
    Moby *owner;                      /* +0x00 */
} TankShotState;

extern int G_levelId;
extern const SOUND_ASSET_HANDLE G_lvl01TankSoundHandle;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id,
    const VEC3 *pos);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack,
    unsigned int level, int replay);
extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId,
    unsigned int damageFlags, unsigned int damageAmount, int type, int strength,
    unsigned int extra);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);

static __inline__ void SetCollisionFilter(EnemyContent *content, int keep, int add)
{
    const FilterMethod *method = &content->vtbl->setCollisionFilter;

    method->call((char *)content + method->thisOffset, keep, add);
}

void Lvl01TankShot_Explode__FP4Moby(Moby *self)
{
    TankShotState *state;
    Moby *owner;
    EnemyContent *content;
    float damage;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &self->pos);
    state = self->state;
    owner = state->owner;
    if (owner != 0) {
        content = (owner->type->info->flags & 0x4000) ? owner->state : 0;
        SetCollisionFilter(content, -1, 8);
    }
    damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xECB512FB, 0xCFFFAA5C, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&self->pos,
        1.0f, damage, self, 0x29, 1, 0xFFFF, 0, 2, 0);
    if (owner != 0) {
        SetCollisionFilter(content, ~8, 0);
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&G_lvl01TankSoundHandle,
        &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
