/* SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a volume fade of a stream instance towards a target over the given time.
 */

typedef struct {
    char pad_00[0x0C];
    float volume;                   /* 0x0C */
    float fadeTime;                 /* 0x10 */
    float fadeTarget;               /* 0x14 */
    float fadeRate;                 /* 0x18 */
} SoundStreamInstance;

void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(SoundStreamInstance *instance, float time, float target)
{
    if (instance != 0) {
        float delta;

        instance->fadeTime = time;
        instance->fadeTarget = target;
        delta = target - instance->volume;
        instance->fadeRate = delta / time;
    }
}
