/* SOUND_SetPitchScale__FUif -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the playback frequency of a sound slot's channel by the given
 * factor, using the default frequency of the channel's current sound. Slot
 * zero is ignored, and nothing happens when the channel has no sound.
 */

struct SoundSlot {
    char pad_00[0x8];
    void *channel;          /* 0x08 */
    char pad_0C[0x10];      /* 0x0C..0x1B */
};

extern struct SoundSlot D_FE_0014152C[];

extern int getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(void *channel, void **sound);
extern int getDefaults__Q24FMOD5SoundPfN21Pi(void *sound, float *frequency, void *a, void *b, void *c);
extern int setFrequency__Q24FMOD7Channelf(void *channel, float frequency);

void SOUND_SetPitchScale__FUif(unsigned int slot, float scale)
{
    struct SoundSlot *entry;
    void *sound;
    float frequency;

    if (slot != 0) {
        entry = &D_FE_0014152C[slot];
        if (getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(entry->channel, &sound) == 0) {
            if (getDefaults__Q24FMOD5SoundPfN21Pi(sound, &frequency, 0, 0, 0) == 0) {
                setFrequency__Q24FMOD7Channelf(entry->channel, frequency * scale);
            }
        }
    }
}
