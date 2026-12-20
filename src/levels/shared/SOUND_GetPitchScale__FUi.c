/* SOUND_GetPitchScale__FUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the pitch scale of a sound slot: the channel's current frequency
 * divided by the default frequency of the sound it is playing. Slot 0, an
 * idle channel, or a failed query gives the unscaled value 1.0.
 */

typedef struct FMOD_Channel FMOD_Channel;
typedef struct FMOD_Sound FMOD_Sound;

struct SoundSlot {
    unsigned char pad_00[8];
    FMOD_Channel *channel;         /* 0x08 */
    unsigned char pad_0C[0x10];    /* 0x0C */
};

extern struct SoundSlot D_FE_0014152C[];

extern int getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(FMOD_Channel *self, FMOD_Sound **sound);
extern int getFrequency__Q24FMOD7ChannelPf(FMOD_Channel *self, float *frequency);
extern int getDefaults__Q24FMOD5SoundPfN21Pi(FMOD_Sound *self, float *frequency, float *volume,
                                             float *pan, int *priority);

float SOUND_GetPitchScale__FUi(unsigned int id)
{
    float scale = 1.0f;
    FMOD_Sound *sound;
    float defaultFrequency;
    float frequency;

    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];

        if (getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(slot->channel, &sound) == 0) {
            if (getDefaults__Q24FMOD5SoundPfN21Pi(sound, &defaultFrequency, 0, 0, 0) == 0) {
                getFrequency__Q24FMOD7ChannelPf(slot->channel, &frequency);
                scale = frequency / defaultFrequency;
            }
        }
    }
    return scale;
}
