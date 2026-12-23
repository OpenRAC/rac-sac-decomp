/* OmniKeyController_PuzzleSolved__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the controller in its solved phase and plays the matching sound.
 */

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

extern SoundHandle D_L04_003D14D0;
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void OmniKeyController_PuzzleSolved__FP4Moby(Moby *moby)
{
    moby->phase = 3;
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D14D0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
