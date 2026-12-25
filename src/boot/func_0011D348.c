/* func_0011D348 -- 356 bytes.
 *
 * A function of the boot executable at 0x0011D348; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Decodes the samples that the current frame of a movie holds for one opened
 * sound track into the given buffer. It walks over the frame's sound blocks to
 * the track's block and decodes it piece by piece. For a track of 16 bits the
 * samples are copied, for one of 8 bits each is reduced to its high byte and
 * made unsigned. Returns the number of bytes written, or 0 without data.
 */

typedef struct {
    unsigned char fields000[0xd0];
    int track_count;                            /* 0x0d0 */
    unsigned char fields0d4[0x10];
    const unsigned char *frame_data;            /* 0x0e4 */
} Bink;

struct BinkAudioDecoder;

typedef struct {
    unsigned int frequency;                     /* 0x00 */
    unsigned int bits;                          /* 0x04 */
    unsigned int channels;                      /* 0x08 */
    unsigned int max_size;                      /* 0x0c */
    Bink *bink;                                 /* 0x10 */
    struct BinkAudioDecoder *decoder;           /* 0x14 */
    int track;                                  /* 0x18 */
} BinkTrack;

extern void func_0012B840(struct BinkAudioDecoder *decoder, short **samples, unsigned int *bytes,
                          const unsigned char *input, const unsigned char **next_input);
extern void func_001270B0(void *, const void *, unsigned int);

unsigned int func_0011D348(BinkTrack *track, unsigned char *target)
{
    const unsigned char *input;
    int i;

    if (track) {
        input = track->bink->frame_data;
        for (i = 0; i < track->bink->track_count; i++) {
            unsigned int chunk = *(const unsigned int *)input;

            input += 4;
            if (i == track->track && chunk) {
                unsigned int total = 0;
                unsigned int remaining = *(const unsigned int *)input;

                input += 4;
                while (remaining) {
                    short *samples;
                    unsigned int bytes;

                    func_0012B840(track->decoder, &samples, &bytes, input, &input);
                    if (bytes > remaining)
                        bytes = remaining;
                    remaining -= bytes;
                    if (track->bits == 16) {
                        func_001270B0(target, samples, bytes);
                    } else {
                        unsigned char *out = target;
                        const short *in;
                        unsigned int j;
                        int value;

                        bytes >>= 1;
                        for (j = 0, in = samples; j < bytes; j++) {
                            value = (*in++ >> 8) + 128;
                            *out++ = value;
                        }
                    }
                    target += bytes;
                    total += bytes;
                }
                return total;
            }
            input += chunk;
        }
    }
    return 0;
}
