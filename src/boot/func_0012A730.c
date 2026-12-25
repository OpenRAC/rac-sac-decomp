/* func_0012A730 -- 456 bytes.
 *
 * A function of the boot executable at 0x0012A730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills the output buffer of a request in blocks of 1,024 bytes. For every
 * block it clears a buffer of 512 integers, lets func_00132740 add the data of
 * each sound in the list D_001B7970 that plays and is not paused, moves the
 * read position of the sound and marks a sound that ran out of data. Then it
 * converts the block to 16-bit samples, which replace the previous contents or
 * are added to them. Returns 1, or 0 when there is no sound.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2600.c.
 */

typedef struct {
    int initial_step;
    int whole_step;
    int position;
    int fraction;
    int volume[2];
    unsigned int flags;
} MixInfo;

typedef struct SoundRecord SoundRecord;
struct SoundRecord {
    unsigned char field00[44];
    unsigned char *start;
    unsigned char *end;
    unsigned char field34[4];
    unsigned char *read;
    unsigned char field3C[4];
    unsigned int filled;
    unsigned char field44[24];
    unsigned int starved;
    unsigned int field60;
    unsigned int playing;
    unsigned char field68[32];
    unsigned int paused;
    MixInfo mix;
    SoundRecord *previous;
    SoundRecord *next;
};

typedef struct {
    int copy;
    unsigned char *output;
    unsigned int size;
} MixRequest;

extern SoundRecord *D_001B7970;
extern void func_001278F8(void *destination, int value, unsigned int count);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00132740(MixInfo *mix, int **output, unsigned char **input, int output_size, int input_size);
extern void func_0012A910(short *dst, int *src);
extern void func_0012A9A0(short *dst, int *src);

int func_0012A730(MixRequest *request)
{
    int mixed[512];
    int *to;
    int *end;
    unsigned char *from;
    unsigned char *output;
    SoundRecord *sound;
    unsigned int block;
    unsigned int size;
    int used;
    int enabled;

    if (D_001B7970 == 0)
        return 0;
    output = request->output;
    for (block = 0; block < request->size / 1024; block++) {
        func_001278F8(mixed, 0, sizeof(mixed));
        for (sound = D_001B7970; sound; sound = sound->next) {
            if (sound->paused == 0 && sound->playing) {
                to = mixed;
                end = to + 512;
                while (to < end) {
                    if (sound->filled == 0) {
                        sound->starved = 1;
                        break;
                    }
                    from = sound->read;
                    if (from == sound->end)
                        from = sound->read = sound->start;
                    size = sound->end - from;
                    if (size > sound->filled)
                        size = sound->filled;
                    func_00132740(&sound->mix, &to, &from, (char *)end - (char *)to, size);
                    used = sound->read - from;
                    enabled = func_0019A4F0();
                    sound->filled += used;
                    if (enabled)
                        func_0019A540();
                    sound->read = from;
                }
            }
        }
        (request->copy ? func_0012A910 : func_0012A9A0)((short *)output, mixed);
        output += 1024;
    }
    return 1;
}
