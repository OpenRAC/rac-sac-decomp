/* HUDSOUND_Play__F9eHUDSOUND -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of the HUD sounds at full volume without a position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_FE_00144960[];

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle,
                                                                          const VEC3 *pos, float volume, float pitch,
                                                                          int a, float b, float c, float d);

int HUDSOUND_Play__F9eHUDSOUND(int sound)
{
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_FE_00144960[sound], 0, 1.0f, 1.0f, 1, 1.0f, 1.0f,
                                                                   1.0f);
    return 1;
}
