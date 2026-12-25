/* ArenaWeight_Dispense__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the explosion and plays the sound that go with the release of an arena weight.
 * The result of the sound call is dropped.
 */

typedef struct Moby Moby;
typedef struct ExplosionConfig ExplosionConfig;
typedef struct ExplosionColorConfig ExplosionColorConfig;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
};

extern ExplosionConfig D_L14_002D61D8;
extern ExplosionColorConfig D_L14_002D6278;
extern SOUND_ASSET_HANDLE D_L14_003D8590;
extern void Explosion_Start__FPC7MATRIX4PC15ExplosionConfigPC20ExplosionColorConfig(const MATRIX4 *matrix,
    const ExplosionConfig *config, const ExplosionColorConfig *colors);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int follow, float range, unsigned char priority, int flags);

void ArenaWeight_Dispense__FP4Moby(Moby *self)
{
    Explosion_Start__FPC7MATRIX4PC15ExplosionConfigPC20ExplosionColorConfig(&self->matrix, &D_L14_002D61D8, &D_L14_002D6278);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D8590, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
