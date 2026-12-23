/* Arena4WaveTube_CloseDoor__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts closing the door of the tube and plays the door sound at its position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
} Moby;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);

void Arena4WaveTube_CloseDoor__FP4Moby(Moby *moby)
{
    moby->mode = 4;
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xB6AB3BB6, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
