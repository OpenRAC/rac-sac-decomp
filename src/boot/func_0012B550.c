/* func_0012B550 -- 748 bytes.
 *
 * A function of the boot executable at 0x0012B550; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates and initializes the decoder of one audio track from the sample
 * rate, the channel count and a flag word. Chooses a transform size of 2048,
 * 1024 or 512 from the rate, folds the channels into the size when flag 1 is
 * clear, allocates the record with its work areas in one block, and converts
 * the band frequency table into transform bins. Returns the record, or 0
 * without memory.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkAudioDecompressOpen.c.
 */

typedef struct {
    unsigned int transform_size;
    float inverse_scale;
    unsigned int buffer_size;
    unsigned int window_size;
    unsigned int channels;
    short *samples;
    unsigned int first_block;
    unsigned int band_count;
    unsigned int *bands;
    int *transform_work;
    void *transform_tables;
    short *overlap;
    unsigned int flags;
} BinkAudio;

extern const unsigned int D_001B7988[25];   /* upper frequency of each band */
extern void func_00121C88(void *target, unsigned int bytes);
extern void *func_00121DD8(unsigned int bytes);
extern void func_001278F8(void *target, int value, unsigned int bytes);
extern float func_001287D0(float value);

BinkAudio *func_0012B550(unsigned int rate, unsigned int channels, unsigned int flags)
{
    void *bands;
    int *transform_work;
    void *transform_tables;
    short *overlap;
    short *samples;
    BinkAudio *audio;
    unsigned int transform_size;
    unsigned int buffer_size;
    unsigned int half_rate;
    unsigned int half_transform;
    unsigned int band_count;
    unsigned int i;

    if (rate >= 44100)
        transform_size = 2048;
    else if (rate >= 22050)
        transform_size = 1024;
    else
        transform_size = 512;

    buffer_size = transform_size * channels * 2;
    if ((flags & 1) == 0) {
        rate *= channels;
        transform_size *= channels;
        channels = 1;
    }
    half_rate = (rate + 1) / 2;
    half_transform = transform_size / 2;

    for (i = 0; i < 25; i++) {
        if (D_001B7988[i] >= half_rate)
            break;
    }
    band_count = i;

    func_00121C88(&bands, (band_count + 1) * 4);
    func_00121C88(&transform_work, ((int)func_001287D0((float)half_transform) + 2) * 4);
    if (flags & 1)
        func_00121C88(&transform_tables, transform_size * 5);
    else
        func_00121C88(&transform_tables, half_transform * 4 - 1);
    func_00121C88(&overlap, buffer_size / 2);
    func_00121C88(&samples, buffer_size);
    audio = func_00121DD8(sizeof(BinkAudio));
    if (audio == 0)
        return 0;

    func_001278F8(audio, 0, sizeof(BinkAudio));
    audio->transform_work = transform_work;
    audio->overlap = overlap;
    audio->bands = bands;
    audio->transform_tables = transform_tables;
    audio->samples = samples;
    audio->transform_size = transform_size;
    audio->buffer_size = buffer_size;
    audio->flags = flags;
    audio->channels = channels;
    audio->band_count = band_count;
    audio->window_size = buffer_size / 16;
    audio->inverse_scale = 2.0f / func_001287D0((float)transform_size);

    for (i = 0; i < band_count; i++) {
        audio->bands[i] = D_001B7988[i] * half_transform / half_rate;
        if (audio->bands[i] == 0)
            audio->bands[i] = 1;
    }
    audio->bands[i] = half_transform;
    audio->transform_work[0] = 0;
    audio->first_block = 1;
    return audio;
}
