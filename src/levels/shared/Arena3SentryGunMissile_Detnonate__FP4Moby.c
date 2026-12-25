/* Arena3SentryGunMissile_Detnonate__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the missile up: an explosion, damage to everything within two units, its sound.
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

extern const SOUND_ASSET_HANDLE D_L14_003D5878;
extern void ENEMYSTATS_DamageInSphere__FUiUiP4VEC3fP4MobyUiUiUi(unsigned int enemy, unsigned int attack, VEC3 *center, float radius, Moby *source, unsigned int a, unsigned int b, unsigned int c);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void Arena3SentryGunMissile_Detnonate__FP4Moby(Moby *self)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(32, &self->pos);
    ENEMYSTATS_DamageInSphere__FUiUiP4VEC3fP4MobyUiUiUi(0xD3E4E1E7, 0xA874E45A, &self->pos, 2.0f, self, 0x29, 1, 0xAE3E);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D5878, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
