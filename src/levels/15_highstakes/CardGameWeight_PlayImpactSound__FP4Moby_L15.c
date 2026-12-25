/* CardGameWeight_PlayImpactSound__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the impact sound of the weight at its position. The value returned by
 * the sound call is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
} Moby;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern SOUND_ASSET_HANDLE D_L15_003972E0;

void CardGameWeight_PlayImpactSound__FP4Moby(Moby *self)
{
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_003972E0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
