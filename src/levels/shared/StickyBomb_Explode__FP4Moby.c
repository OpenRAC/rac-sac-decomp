/* StickyBomb_Explode__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages everything close to the bomb, plays the explosion effect and sound
 * and destroys the bomb.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE g_rssSoundHandle[];
extern float VehicleEnemy_GetDamageModifier__Fv(void);
extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int damageAmount, int type, int strength, unsigned int extra);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

void StickyBomb_Explode__FP4Moby(Moby *self)
{
    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
        &self->pos, 0.5f, 2.0f * VehicleEnemy_GetDamageModifier__Fv(), self, 0x29, 1, 0xAE3E, 0, 2, 0);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &self->pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, GetSound(g_rssSoundHandle, 10), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
