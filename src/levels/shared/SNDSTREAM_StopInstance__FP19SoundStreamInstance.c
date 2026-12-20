/* SNDSTREAM_StopInstance__FP19SoundStreamInstance -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the FMOD channel of a streamed sound instance, clears its channel
 * and handle fields and clears the instance flag bit 0x10.
 * Returns 1 when an instance was given, 0 for a null instance.
 */

typedef struct SoundStreamInstance {
    void *m_00;                    /* 0x00 */
    void *channel;                 /* 0x04 */
    unsigned char pad_08[0x14];    /* 0x08 */
    int flags;                     /* 0x1C */
} SoundStreamInstance;

extern int stop__Q24FMOD7Channel(void *channel);

int SNDSTREAM_StopInstance__FP19SoundStreamInstance(SoundStreamInstance *instance)
{
    if (instance != 0) {
        if (instance->channel != 0) {
            stop__Q24FMOD7Channel(instance->channel);
            instance->channel = 0;
        }
        if (instance->m_00 != 0)
            instance->m_00 = 0;
        instance->flags &= ~0x10;
        return 1;
    }
    return 0;
}
