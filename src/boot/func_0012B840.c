/* func_0012B840 -- 320 bytes.
 *
 * A function of the boot executable at 0x0012B840; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Decodes one block of Bink audio into the sample buffer of the decoder.
 * Except for the first block it cross-fades the start of the block with the
 * saved tail of the previous one, then saves the new tail. It optionally
 * returns the sample pointer, the number of usable bytes and the address after
 * the consumed input.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkAudioDecompress.c.
 */

struct BinkAudioDecoder {
    unsigned int transform_size;
    float inverse_scale;
    unsigned int output_bytes;
    unsigned int overlap_bytes;
    unsigned int channels;
    short *samples;
    int first_block;
    unsigned int band_count;
    unsigned int *bands;
    void *transform;
    void *transform_tables;
    short *overlap;
    unsigned int flags;
};

extern unsigned int func_0012B060(unsigned int, float, unsigned int,
                                 unsigned int, void *, void *, short *,
                                 const unsigned char *, unsigned int,
                                 unsigned int *);
extern void func_001270B0(void *, const void *, unsigned int);

void func_0012B840(struct BinkAudioDecoder *decoder, short **samples,
                         unsigned int *bytes, const unsigned char *input,
                         const unsigned char **next_input)
{
    unsigned int used = func_0012B060(decoder->transform_size,
        decoder->inverse_scale, decoder->channels, decoder->flags,
        decoder->transform, decoder->transform_tables, decoder->samples,
        input, decoder->band_count, decoder->bands);

    if (decoder->first_block) {
        decoder->first_block = 0;
    } else {
        unsigned int length = decoder->overlap_bytes >> 1;
        unsigned int i = 0;

        if (i < length) {
            short *old = decoder->overlap;
            short *current = decoder->samples;

            do {
                *current = (*current * i + *old * (length - i)) / length;
                ++current;
                ++old;
            } while (++i < length);
        }
    }

    func_001270B0(decoder->overlap, (unsigned char *)decoder->samples
        + (decoder->output_bytes - decoder->overlap_bytes), decoder->overlap_bytes);
    if (bytes)
        *bytes = decoder->output_bytes - decoder->overlap_bytes;
    if (samples)
        *samples = decoder->samples;
    if (next_input)
        *next_input = input + used;
}
