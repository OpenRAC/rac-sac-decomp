/* EnemyVehicleMissile_Detonate__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up a missile of an enemy vehicle: damage around it, the flight sound replaced by the
 * explosion, the effect, and the end of the moby. The result of the damage call and the handle
 * of the explosion sound are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int data[2]; } SoundHandle;

typedef struct MissileVars {
    char pad_00[0x24];
    unsigned int sound;         /* 0x24 */
} MissileVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    MissileVars *vars;          /* 0x58 */
} Moby;

extern SoundHandle g_l09rSoundHandle[];
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int damageAmount, int type, int strength, unsigned int extra);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ SoundHandle *Sound(int i)
{
    return &g_l09rSoundHandle[i];
}

void EnemyVehicleMissile_Detonate__FP4Moby(Moby *moby)
{
    MissileVars *vars = moby->vars;

    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&moby->pos, 0.5f, 8.0f, moby, 0x29, 1, 0xAE3E, 0, 2, 0);
    MOBY_StopSound__FUi(vars->sound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(21), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(4, &moby->pos);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
