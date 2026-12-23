/* SNDSTREAM_IsFading__FP19SoundStreamInstance -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a sound stream still has fade time left.
 */

typedef struct SoundStreamInstance {
    void *m_00;                     /* 0x00 */
    void *channel;                  /* 0x04 */
    char pad_08[8];
    float fadeTime;                 /* 0x10 */
    char pad_14[8];
    int flags;                      /* 0x1C */
} SoundStreamInstance;

static __inline__ unsigned char HasFadeTime(const SoundStreamInstance *stream)
{
    return stream->fadeTime > 0.0f;
}

int SNDSTREAM_IsFading__FP19SoundStreamInstance(SoundStreamInstance *stream)
{
    return stream != 0 ? HasFadeTime(stream) : 0;
}
