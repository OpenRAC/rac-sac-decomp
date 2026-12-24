/* PirateCannonShot_Detonate__FP4Moby -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the cannon ball up: every moby within three units is damaged, the more the farther away it is, then the explosion is heard and the ball is destroyed.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef int (*DamageFn)(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFn damage;                /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
};

extern unsigned int G_levelId;
extern SOUND_ASSET_HANDLE D_L23_00340790;

extern float sqrtf(float x);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **mobys, int max, const VEC3 *center, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* The copy that is passed by value. */
static __inline__ SOUND_ASSET_HANDLE *CopyHandle(SOUND_ASSET_HANDLE *out, const SOUND_ASSET_HANDLE *in)
{
    *out = *in;
    return out;
}

static __inline__ void PlaySoundAt(const SOUND_ASSET_HANDLE *sound, const Moby *moby)
{
    SOUND_ASSET_HANDLE handle;

    if (SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(CopyHandle(&handle, sound))) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(sound, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
}

void PirateCannonShot_Detonate__FP4Moby(Moby *self)
{
    Moby *mobys[16];
    float radius = 3.0f;
    float damage;
    unsigned int count, i;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2A, &self->pos);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, &self->pos, radius, 0x29, 1, 0xFFFF, 1);
    damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x52E9E478, 0x972BED7D, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    for (i = 0; i < count; i++) {
        Moby *target = mobys[i];

        if (target->type->damage != 0) {
            float distance = Distance(&target->pos, &self->pos);
            float scale = distance / radius;

            target->type->damage(target, damage * scale, 0, 2, &self->pos, &self->up, self);
        }
    }
    PlaySoundAt(&D_L23_00340790, self);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
