/* func_0011BF90 -- 448 bytes.
 *
 * A function of the boot executable at 0x0011BF90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pauses the movie, unregisters its read and sound callbacks and clears the
 * global handler of each kind that is no longer used. Closes and frees every
 * sound track, releases the shared color conversion buffers, frees the file
 * buffer or closes the file reader, then clears the 0x388 byte record and
 * frees it. Does nothing for a null movie.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkClose.c.
 */

struct BinkSoundTrack {
    unsigned char fields00[0x1c];
    void (*close)(struct BinkSoundTrack *);
    unsigned char fields20[0x0c];
    void *allocation;
    unsigned char fields30[0x0c];
    void *decoder;
    unsigned char fields40[0x13c];
};

struct BinkIo {
    unsigned char fields00[0x14];
    void (*close)(struct BinkIo *);
    unsigned char fields18[0xec];
};

struct Bink {
    unsigned char fields00[0x20];
    unsigned int flags;
    unsigned char fields24[0xc4];
    void *file_buffer;
    unsigned int field_ec;
    struct BinkIo io;
    unsigned char io_callback[0x40];
    void *io_allocation;
    unsigned char fields238[0xb0];
    unsigned int sound_count;
    unsigned int field2ec;
    struct BinkSoundTrack *tracks;
    unsigned char fields2f4[0x4c];
    unsigned char sound_callback[0x44];
    void *allocation;
};

extern int D_001B2D2C;
extern int D_001B2D30;
extern void func_0012B980(void *);
extern int func_0011C398(struct Bink *, int);
extern int func_00121FD0(int, void *, int, void *, int);
extern void func_00124818(void);
extern void func_00121F68(void *);
extern void func_001278F8(void *, int, unsigned int);

void func_0011BF90(struct Bink *bink)
{
    unsigned int i;
    int io_handler;
    int sound_handler;

    if (!bink)
        return;

    func_0011C398(bink, 1);
    io_handler = (!(bink->flags & 0x08000000) && !bink->file_buffer) ? D_001B2D2C : 0;
    sound_handler = bink->sound_count ? D_001B2D30 : 0;
    switch (func_00121FD0(io_handler, bink->io_callback, sound_handler, bink->sound_callback, 1)) {
    case 1:
        D_001B2D2C = 0;
        break;
    case 2:
        D_001B2D30 = 0;
        break;
    case 3:
        D_001B2D2C = 0;
        D_001B2D30 = 0;
        break;
    }

    for (i = 0; i < bink->sound_count; ++i) {
        bink->tracks[i].close(&bink->tracks[i]);
        func_0012B980(bink->tracks[i].decoder);
        if (bink->tracks[i].allocation)
            func_00121F68(bink->tracks[i].allocation);
    }
    func_00124818();
    if (bink->file_buffer) {
        if (!(bink->flags & 0x04000000))
            func_00121F68(bink->file_buffer);
    } else {
        bink->io.close(&bink->io);
        func_00121F68(bink->io_allocation);
    }
    if (bink->allocation)
        func_00121F68(bink->allocation);
    func_001278F8(bink, 0, sizeof(*bink));
    func_00121F68(bink);
}
