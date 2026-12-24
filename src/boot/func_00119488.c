/* func_00119488 -- 832 bytes.
 *
 * A function of the boot executable at 0x00119488; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves decoded sound from the ring buffer of every track to its output
 * device. It does nothing without a device function or when the sound callback
 * cannot be suspended. For each track it repeats while the device is ready and
 * enough sound is buffered: it locks device memory, copies or converts to 8
 * bit samples, wraps at the end of the ring, advances the read position and
 * unlocks the device with the number of bytes.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA4530.c.
 */

typedef struct BinkSound BinkSound;

struct BinkSound {
    int (*ready)(BinkSound *sound);
    int (*lock)(BinkSound *sound, unsigned char **buffer, unsigned int *bytes);
    void (*unlock)(BinkSound *sound, unsigned int bytes);
    unsigned char fields0c[0x20];
    unsigned char *start;
    unsigned char *end;
    unsigned char *write;
    unsigned char *read;
    void *decoder;
    unsigned int buffered;
    unsigned int eight_bits;
    int last_frame;
    unsigned char fields4c[8];
    unsigned int threshold;
    unsigned int block_mask;
    unsigned char fields5c[0x120];
};

typedef struct {
    unsigned char fields00[0x0c];
    int frame;
    unsigned char fields10[0x2d8];
    unsigned int track_count;
    unsigned char fields2ec[4];
    BinkSound *tracks;
    unsigned char fields2f4[0x4c];
    unsigned char sound_callback[0x40];
} Bink;

extern int D_001B2D30;
extern int func_00121FF8(int handler, void *state);
extern void func_00122010(int handler, void *state);
extern void func_001270B0(void *destination, const void *source, unsigned int bytes);

static __inline__ unsigned char *CopyAsBytes(unsigned char *out, const unsigned char *in, unsigned int bytes)
{
    const short *samples = (const short *)in;
    unsigned int count = bytes >> 1;

    while (count) {
        *out = (*samples >> 8) - 128;
        out++;
        samples++;
        count--;
    }
    return out;
}

void func_00119488(Bink *bink)
{
    unsigned int i;

    if (bink->tracks[bink->track_count - 1].ready == 0)
        return;
    if (!func_00121FF8(D_001B2D30, bink->sound_callback))
        return;
    for (i = 0; i < bink->track_count; i++) {
        while (bink->tracks[i].ready(&bink->tracks[i])) {
            unsigned char *out;
            unsigned int bytes;
            unsigned int first;

            if (bink->tracks[i].buffered <= bink->tracks[i].threshold
                && (bink->frame <= bink->tracks[i].last_frame || bink->tracks[i].buffered == 0))
                break;
            if (!bink->tracks[i].lock(&bink->tracks[i], &out, &bytes))
                break;
            if (bink->tracks[i].eight_bits)
                bytes <<= 1;
            if (bytes > bink->tracks[i].buffered)
                bytes = bink->tracks[i].buffered;
            if (bink->frame <= bink->tracks[i].last_frame)
                bytes &= bink->tracks[i].block_mask << bink->tracks[i].eight_bits;
            bink->tracks[i].buffered -= bytes;
            first = bink->tracks[i].end - bink->tracks[i].read;
            if (first < bytes) {
                if (first) {
                    if (bink->tracks[i].eight_bits) {
                        out = CopyAsBytes(out, bink->tracks[i].read, first);
                    } else {
                        func_001270B0(out, bink->tracks[i].read, first);
                        out += first;
                    }
                }
                if (bink->tracks[i].eight_bits)
                    CopyAsBytes(out, bink->tracks[i].start, bytes - first);
                else
                    func_001270B0(out, bink->tracks[i].start, bytes - first);
                bink->tracks[i].read = bink->tracks[i].start + (bytes - first);
            } else {
                if (bink->tracks[i].eight_bits)
                    CopyAsBytes(out, bink->tracks[i].read, bytes);
                else
                    func_001270B0(out, bink->tracks[i].read, bytes);
                bink->tracks[i].read += bytes;
            }
            if (bink->tracks[i].eight_bits)
                bytes >>= 1;
            bink->tracks[i].unlock(&bink->tracks[i], bytes);
        }
    }
    func_00122010(D_001B2D30, bink->sound_callback);
}
