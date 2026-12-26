/* SecurityLaserRotating_Goop__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Covers a rotating security laser with goop: opens its door, stops its beam and the sound
 * of the beam, plays the sound of the goop and turns the laser off for good.
 *
 * The retail code also sets the handle of the sound to no sound first; the handle of the
 * sound that is found overwrites it before it is read.
 */

struct SOUND_ASSET_HANDLE {
    unsigned int bank;                      /* 0x00 */
    unsigned int index;                     /* 0x04 */
    SOUND_ASSET_HANDLE() : bank(0), index(0xFFFFFFFF) {}
    SOUND_ASSET_HANDLE(const SOUND_ASSET_HANDLE &other);
};

struct SecurityLaserBeam {
    char pad_00[0x120];
};

struct SecurityLaserState {
    char pad_00[4];
    SecurityLaserBeam beam;                 /* 0x004 */
    unsigned int sound;                     /* 0x124 */
};

struct Moby {
    char pad_00[0x45];
    unsigned char state;                    /* 0x45 */
    char pad_46[0x12];
    SecurityLaserState *data;               /* 0x58 */
    unsigned int door;                      /* 0x5C */
    char pad_60[0x14];
    unsigned short flags;                   /* 0x74 */
};

extern void GLOBALVARS_SetDoorOpen(unsigned int door);
extern void SecurityLaserBeam_Stop(SecurityLaserBeam *beam);
extern bool SOUND_IsHandleValid(unsigned int handle);
extern void SOUND_StopPositionalSound(unsigned int handle, bool fade);
extern SOUND_ASSET_HANDLE LOADER_FindSound(unsigned int bank, unsigned int id);
extern unsigned int MOBY_PlaySound(Moby *moby, const SOUND_ASSET_HANDLE &sound, float volume, float pitch, bool follow,
    float range, unsigned char channel, bool loop) __asm__("MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4");

extern "C" void SecurityLaserRotating_Goop__FP4Moby(Moby *moby)
{
    SecurityLaserState *data = moby->data;

    moby->flags &= ~4;
    GLOBALVARS_SetDoorOpen(moby->door);
    if (moby->state == 1)
        SecurityLaserBeam_Stop(&data->beam);
    if (SOUND_IsHandleValid(data->sound)) {
        SOUND_StopPositionalSound(data->sound, false);
        data->sound = 0;
    }

    SOUND_ASSET_HANDLE sound;

    sound = LOADER_FindSound(0x89EC6BAB, 0x953EC4EE);
    MOBY_PlaySound(moby, sound, 1.0f, 1.0f, true, 1.0f, 0, false);
    moby->state = 2;
}
