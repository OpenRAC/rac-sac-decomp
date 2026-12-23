/* Vacuum_PlaySuckSound__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the vacuum's suction sound on the given moby at full volume and normal
 * pitch.
 */

typedef struct Moby Moby;

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

extern const SoundHandle D_L11_003CAFC0;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SoundHandle *sound, float volume, float pitch, int b,
    float distance, unsigned char c, int d);

void Vacuum_PlaySuckSound__FP4Moby(Moby *moby)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003CAFC0, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
}
