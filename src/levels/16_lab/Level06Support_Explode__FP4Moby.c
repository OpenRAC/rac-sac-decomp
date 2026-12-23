/* Level06Support_Explode__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws the shrapnel of the support, plays its explosion sound and destroys it.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L16_003BCA88;

extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow,
    float distance, unsigned char channel, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Level06Support_Explode__FP4Moby(Moby *self)
{
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui((const MATRIX4 *)self, 0xA534C025);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BCA88, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
