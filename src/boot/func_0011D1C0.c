/* func_0011D1C0 -- 388 bytes.
 *
 * A function of the boot executable at 0x0011D1C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens one sound track of a movie for reading its samples without playing
 * them. Checks the track number and that bit 28 or bit 31 of the track's type
 * is set, opens the audio decoder, and allocates a record with the sample rate,
 * the bits per sample, the channel count, the largest size of one frame's
 * samples, the movie and the track number. Adds the memory used to the movie's
 * total. Returns the record, or 0 when anything fails.
 */

typedef struct {
    unsigned char fields000[0xd0];
    int track_count;                            /* 0x0d0 */
    unsigned char fields0d4[0x174];
    unsigned int *track_sizes;                  /* 0x248 */
    unsigned int *track_types;                  /* 0x24c */
    unsigned char fields250[0x40];
    unsigned int memory;                        /* 0x290 */
} Bink;

typedef struct BinkAudio BinkAudio;

typedef struct {
    unsigned int frequency;                     /* 0x00 */
    unsigned int bits;                          /* 0x04 */
    unsigned int channels;                      /* 0x08 */
    unsigned int max_size;                      /* 0x0c */
    Bink *bink;                                 /* 0x10 */
    BinkAudio *decoder;                         /* 0x14 */
    int track;                                  /* 0x18 */
} BinkTrack;

extern BinkAudio *func_0012B550(unsigned int rate, unsigned int channels, unsigned int flags);
extern void func_0012B980(int);
extern int func_00121E88(void);
extern void *func_00121DD8(unsigned int bytes);
extern void func_001278F8(void *target, int value, unsigned int bytes);

static __inline__ unsigned int DecoderFlags(unsigned int type)
{
    unsigned int flags = 0;

    if (!(type >> 31))
        flags = (type >> 28) & 1;
    return flags;
}

static __inline__ BinkAudio *OpenDecoder(unsigned int type)
{
    return func_0012B550(type & 0xffff, ((type >> 29) & 1) + 1, DecoderFlags(type));
}

static __inline__ void *Allocate(Bink *bink, unsigned int bytes)
{
    unsigned int total = func_00121E88() + bytes;

    bink->memory += total;
    return func_00121DD8(bytes);
}

BinkTrack *func_0011D1C0(Bink *bink, unsigned int index)
{
    if (bink && index < bink->track_count) {
        BinkTrack *track;
        BinkAudio *decoder;

        if (!(bink->track_types[index] >> 31) && !((bink->track_types[index] >> 28) & 1))
            return 0;
        decoder = OpenDecoder(bink->track_types[index]);
        if (!decoder)
            return 0;
        track = Allocate(bink, sizeof(BinkTrack));
        if (!track) {
            func_0012B980((int)decoder);
            return 0;
        }
        func_001278F8(track, 0, sizeof(BinkTrack));
        track->bink = bink;
        track->decoder = decoder;
        track->frequency = bink->track_types[index] & 0xffff;
        track->bits = ((bink->track_types[index] >> 27) & 8) + 8;
        track->channels = ((bink->track_types[index] >> 29) & 1) + 1;
        track->max_size = (bink->track_sizes[index] + 3) & ~3;
        if (track->bits == 8)
            track->max_size >>= 1;
        track->track = index;
        return track;
    }
    return 0;
}
