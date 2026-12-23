/* func_L14_10AF38 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the object up at the given matrix: starts the explosion, plays its
 * sound and destroys the object.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;
typedef struct ExplosionConfig ExplosionConfig;
typedef struct ExplosionColorConfig ExplosionColorConfig;

extern const ExplosionConfig D_L14_002D7A80;
extern const ExplosionColorConfig D_L14_002D7B20;
extern SOUND_ASSET_HANDLE D_L14_003DA578;

extern void Explosion_Start__FPC7MATRIX4PC15ExplosionConfigPC20ExplosionColorConfig(
    const MATRIX4 *matrix, const ExplosionConfig *config, const ExplosionColorConfig *colors);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int a, float b,
    unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void func_L14_10AF38(Moby *self, const MATRIX4 *matrix)
{
    Explosion_Start__FPC7MATRIX4PC15ExplosionConfigPC20ExplosionColorConfig(matrix, &D_L14_002D7A80,
                                                                            &D_L14_002D7B20);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003DA578, 1.0f, 1.0f, 1, 1.0f,
                                                          0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
