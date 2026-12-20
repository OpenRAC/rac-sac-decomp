/* SOUND_GetVolume__FUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the current volume of a sound slot. The slot's channel reports its
 * volume, and when a sound is playing the volume is scaled by that sound's
 * default volume. Slot 0 and failed queries return the unscaled value (1.0
 * when the channel is not queried).
 */

typedef struct FMOD_Channel FMOD_Channel;
typedef struct FMOD_Sound FMOD_Sound;

struct SoundSlot {
    unsigned char pad_00[8];
    FMOD_Channel *channel;         /* 0x08 */
    unsigned char pad_0C[0x10];    /* 0x0C */
};

extern struct SoundSlot D_FE_0014152C[];

extern int getVolume__Q24FMOD7ChannelPf(FMOD_Channel *self, float *volume);
extern int getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(FMOD_Channel *self, FMOD_Sound **sound);
extern int getDefaults__Q24FMOD5SoundPfN21Pi(FMOD_Sound *self, float *frequency, float *volume,
                                             float *pan, int *priority);

float SOUND_GetVolume__FUi(unsigned int id)
{
    float volume = 1.0f;
    FMOD_Sound *sound;
    float defaultVolume;

    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];

        getVolume__Q24FMOD7ChannelPf(slot->channel, &volume);
        if (getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(slot->channel, &sound) == 0) {
            if (getDefaults__Q24FMOD5SoundPfN21Pi(sound, 0, &defaultVolume, 0, 0) == 0)
                volume = volume / defaultVolume;
        }
    }
    return volume;
}
