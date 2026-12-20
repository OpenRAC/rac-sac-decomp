/* SOUND_SetVolume__FUif -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the volume of the channel held by a sound slot. The requested scale is
 * multiplied by the sound's default volume and clamped to 1.0 before it is
 * applied to the channel.
 */

typedef struct FMOD_Channel FMOD_Channel;
typedef struct FMOD_Sound FMOD_Sound;

typedef struct SoundSlot {
    unsigned char pad_00[0x8];   /* 0x00 */
    FMOD_Channel *channel;       /* 0x08 */
    unsigned char pad_0C[0x10];  /* 0x0C */
} SoundSlot;                     /* size 0x1C */

extern SoundSlot D_FE_0014152C[];

extern int getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(FMOD_Channel *channel,
                                                          FMOD_Sound **sound);
extern int getDefaults__Q24FMOD5SoundPfN21Pi(FMOD_Sound *sound, float *frequency,
                                            float *volume, float *pan,
                                            int *priority);
extern void setVolume__Q24FMOD7Channelf(FMOD_Channel *channel, float volume);

void SOUND_SetVolume__FUif(unsigned int index, float scale)
{
    if (index != 0) {
        SoundSlot *slot = &D_FE_0014152C[index];
        FMOD_Sound *sound;
        float defaultVolume;

        if (getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(slot->channel, &sound) == 0) {
            if (getDefaults__Q24FMOD5SoundPfN21Pi(sound, 0, &defaultVolume, 0, 0) == 0) {
                float volume = scale * defaultVolume;

                volume = (1.0f < volume) ? 1.0f : volume;
                setVolume__Q24FMOD7Channelf(slot->channel, volume);
            }
        }
    }
}
