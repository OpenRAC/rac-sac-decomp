/* SNDSTREAM_IsPlaying__FP19SoundStreamInstance -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a sound stream is playing: asks its channel, or without one
 * reads the stream's own flag.
 */

typedef struct SoundStreamInstance {
    void *m_00;                     /* 0x00 */
    void *channel;                  /* 0x04 */
    char pad_08[8];
    float fadeTime;                 /* 0x10 */
    char pad_14[8];
    int flags;                      /* 0x1C */
} SoundStreamInstance;

extern int isPlaying__Q24FMOD7ChannelPb(void *channel, unsigned char *playing);

int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(SoundStreamInstance *stream)
{
    if (stream != 0) {
        if (stream->channel != 0) {
            unsigned char playing = 0;

            isPlaying__Q24FMOD7ChannelPb(stream->channel, &playing);
            return playing;
        }
        return (stream->flags >> 4) & 1;
    }
    return 0;
}
