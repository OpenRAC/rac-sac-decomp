/* Skier_PlaySound__FPC4VEC310SkierSound -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of the skier's sounds at a position.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L08_00321BF0[];

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);

void Skier_PlaySound__FPC4VEC310SkierSound(const VEC3 *pos, int sound)
{
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L08_00321BF0[sound], pos, 1.0f,
                                                                    1.0f, 1, 1.0f, 1.0f, 1.0f);
}
