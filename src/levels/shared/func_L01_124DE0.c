/* func_L01_124DE0 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of the two sounds of the owner at a position and returns the result.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

/* One sound of the type: its identifiers and the handle found for them. */
typedef struct TypeSound {
    unsigned int bank;                  /* 0x00 */
    unsigned int id;                    /* 0x04 */
    SOUND_ASSET_HANDLE handle;          /* 0x08 */
} TypeSound;

typedef struct SoundOwner {
    char pad_00[0x3C];
    TypeSound sounds[2];                /* 0x3C */
} SoundOwner;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch,
    int restart, float minDistance, float maxDistance, float falloff);

int func_L01_124DE0(SoundOwner *self, int index, const VEC3 *pos)
{
    return SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &self->sounds[index].handle, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
