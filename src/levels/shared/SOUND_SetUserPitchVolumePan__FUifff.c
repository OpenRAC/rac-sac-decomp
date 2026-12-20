/* SOUND_SetUserPitchVolumePan__FUifff -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies user pitch, volume and pan scales to a sound slot's channel,
 * relative to the default frequency of the channel's current sound. Slot
 * zero is ignored, and nothing happens when the channel has no sound.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SOUND_SetPitchScale__FUif.c.
 */

struct SoundSlot {
    char pad_00[0x8];
    void *channel;          /* 0x08 */
    char pad_0C[0x10];      /* 0x0C..0x1B */
};

extern struct SoundSlot D_FE_0014152C[];

extern int getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(void *channel, void **sound);
extern int getDefaults__Q24FMOD5SoundPfN21Pi(void *sound, float *frequency, float *volume, float *pan, void *c);
extern int setFrequency__Q24FMOD7Channelf(void *channel, float frequency);
extern int setVolume__Q24FMOD7Channelf(void *channel, float volume);
extern int setPan__Q24FMOD7Channelf(void *channel, float pan);

void SOUND_SetUserPitchVolumePan__FUifff(unsigned int slot, float pitch, float volume, float pan)
{
    struct SoundSlot *entry;
    void *sound;
    float frequency;
    float vol;
    float pn;

    if (slot != 0) {
        entry = &D_FE_0014152C[slot];
        if (getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(entry->channel, &sound) == 0) {
            if (getDefaults__Q24FMOD5SoundPfN21Pi(sound, &frequency, &vol, &pn, 0) == 0) {
                setFrequency__Q24FMOD7Channelf(entry->channel, frequency * pitch);
                setVolume__Q24FMOD7Channelf(entry->channel, vol * volume);
                setPan__Q24FMOD7Channelf(entry->channel, pn * pan);
            }
        }
    }
}
