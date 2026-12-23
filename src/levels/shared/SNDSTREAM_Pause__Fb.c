/* SNDSTREAM_Pause__Fb -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pauses or resumes every stream channel. A channel stays paused while the
 * global pause flag is set.
 */

typedef struct FMOD_Channel FMOD_Channel;

typedef struct SndStream {
    int field_00;               /* 0x00 */
    FMOD_Channel *channel;      /* 0x04 */
    char pad_08[0x1C];
} SndStream;

extern SndStream D_FE_00141478[5];
extern unsigned char D_FE_000F4E1D;

extern int setPaused__Q24FMOD7Channelb(FMOD_Channel *channel, int paused);

void SNDSTREAM_Pause__Fb(int paused)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (D_FE_00141478[i].channel != 0) {
            setPaused__Q24FMOD7Channelb(D_FE_00141478[i].channel, paused || D_FE_000F4E1D);
        }
    }
}
