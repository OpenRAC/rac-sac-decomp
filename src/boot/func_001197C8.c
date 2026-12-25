/* func_001197C8 -- 4816 bytes.
 *
 * Opens a Bink movie from a file, a user supplied reader or memory and
 * returns its player state, or 0 with an error text in D_00288708. It checks
 * the header, allocates the state with its tables, finds the highest data
 * rate over one second, and allocates the picture buffers unless the caller
 * provides them. It then sets up reading, either preloading the whole file or
 * using a read buffer, reads the first frame and opens a sound output and a
 * decoder for every selected audio track.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkOpen.c.
 */

/* The working flag of the reader is volatile because the completion handler
 * uses it at interrupt time.
 */
typedef struct BinkIO BinkIO;
typedef struct BinkSound BinkSound;
typedef struct Bink Bink;
typedef struct BinkAudio BinkAudio;

struct BinkIO {
    unsigned int (*read_header)(BinkIO *io, int offset, void *destination, unsigned int size);
    unsigned int (*read_frame)(BinkIO *io, unsigned int frame, unsigned int offset, void *destination, unsigned int size);
    unsigned int (*buffer_size)(BinkIO *io, unsigned int size);
    void (*set_buffer)(BinkIO *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate);
    int (*idle)(BinkIO *io);
    void (*close)(BinkIO *io);
    unsigned int field18;
    Bink *owner;
    unsigned int failed;
    unsigned char field24[16];
    volatile unsigned int working;
    unsigned char field38[188];
    void (*suspend_callback)(BinkIO *io);
    int (*try_suspend_callback)(BinkIO *io);
    void (*resume_callback)(BinkIO *io);
    void (*idle_on_callback)(void);
    unsigned char callback[64];
};

struct BinkSound {
    unsigned char field00[28];
    void (*close)(BinkSound *sound);
    unsigned char field20[8];
    unsigned int size;
    unsigned char *start;
    unsigned char *end;
    unsigned char *write;
    unsigned char *read;
    unsigned int decoder;
    unsigned int filled;
    int mono;
    unsigned int last_frame;
    unsigned int prefill;
    unsigned char field50[8];
    unsigned int delay;
    unsigned int field5C;
    int threaded;
    unsigned int field64;
    unsigned int latency;
    unsigned int scale;
    unsigned char field70[268];
};

typedef struct {
    int allocate;
    void *buffer;
    unsigned int pitch;
} BinkPlane;

typedef struct {
    BinkPlane y;
    BinkPlane cr;
    BinkPlane cb;
    BinkPlane alpha;
} BinkPlanes;

typedef struct {
    int count;
    unsigned int width;
    unsigned int height;
    unsigned int chroma_width;
    unsigned int chroma_height;
    unsigned int current;
    BinkPlanes frames[2];
} BinkBuffers;

typedef struct {
    unsigned int marker;
    unsigned int size;
    unsigned int frames;
    unsigned int largest_frame;
    unsigned int internal_frames;
    unsigned int width;
    unsigned int height;
    unsigned int rate;
    unsigned int rate_divisor;
    unsigned int flags;
    unsigned int tracks;
} BinkHeader;

struct Bink {
    unsigned int width;
    unsigned int height;
    int frames;
    unsigned int frame;
    unsigned int last_frame;
    unsigned int rate;
    unsigned int rate_divisor;
    unsigned int paused;
    unsigned int open_flags;
    unsigned int file_flags;
    unsigned int size;
    unsigned char field2C[140];
    BinkBuffers *buffers;
    unsigned char *mask;
    unsigned int mask_pitch;
    unsigned int mask_size;
    unsigned int largest_frame;
    unsigned int internal_frames;
    int tracks;
    unsigned int peak_rate;
    int peak_frame;
    unsigned char fieldDC[8];
    void *compressed;
    unsigned char *preloaded;
    unsigned int *offsets;
    BinkIO io;
    void *io_buffer;
    unsigned int io_size;
    unsigned int decoded_width;
    unsigned int decoded_height;
    int *playing;
    unsigned int *track_sizes;
    unsigned int *track_types;
    int *track_ids;
    unsigned char field254[28];
    unsigned int late_limit;
    unsigned char field274[20];
    int sound_on;
    int video_on;
    unsigned int memory;
    unsigned char field294[12];
    unsigned int open_time;
    unsigned int file_rate;
    unsigned int file_rate_divisor;
    unsigned int history;
    unsigned int field2B0;
    unsigned int *history0;
    unsigned int *history1;
    unsigned int *history2;
    unsigned int *history3;
    unsigned int *history4;
    unsigned int *history5;
    unsigned int *history6;
    unsigned char field2D0[8];
    unsigned int clock;
    int clock_reset;
    unsigned int field2E0;
    unsigned int mask_limit;
    unsigned int playing_count;
    unsigned int field2EC;
    BinkSound *sounds;
    unsigned int field2F4;
    unsigned int skipped;
    unsigned int field2FC;
    unsigned int bundles[9];
    unsigned char field324[28];
    unsigned char sound_callback[64];
    int all_keys;
    BinkBuffers *own_buffers;
};

typedef int (*BinkOpenIO)(BinkIO *io, const char *name, unsigned int flags);
typedef int (*BinkOpenSound)(BinkSound *sound, unsigned int rate, unsigned int bits, unsigned int channels,
                             unsigned int flags, Bink *bink);

extern const char D_001FBD70[]; /* "Error opening file." */
extern const char D_001FBD88[]; /* "Not a Bink file." */
extern const char D_001FBDA0[]; /* "The file doesn't contain any compressed frames yet." */
extern const char D_001FBDD8[]; /* "Out of memory." */
extern const char D_001FBDE8[]; /* "Error reading Bink header." */
extern BinkOpenSound D_001B2D24;
extern int D_001B2D28;
extern int D_001B2D30;
extern int D_001B2D34;
extern int D_001B2D38;
extern int D_001B2D3C;
extern unsigned int D_001B2D40;
extern int D_001B2D48[];
extern BinkOpenIO D_001B2D68;
extern char D_00288708[];
extern unsigned int D_00288808;

extern int func_00129378(BinkIO *io, const char *name, unsigned int flags);
extern void func_001278F8(void *destination, int value, unsigned int count);
extern void func_001270B0(void *destination, const void *source, unsigned int count);
extern unsigned int func_00126F68(void);
extern unsigned int func_00128670(unsigned int a, unsigned int b, unsigned int divisor);
extern void func_00121C88(void *result, unsigned int bytes);
extern int func_00121E88(void);
extern void *func_00121DD8(unsigned int bytes);
extern void func_00121F68(void *block);
extern void func_001201C0(unsigned int *sizes, unsigned int width);
extern void func_00119488(Bink *bink);
extern BinkAudio *func_0012B550(unsigned int rate, unsigned int channels, unsigned int flags);
extern int func_00121FB8(int priority);
extern void func_00121FF0(int handler);
extern void func_00121FC0(int handler, void *state, int (*check)(void *state, int token),
                                    void (*service)(void *state, int token));

extern void func_0011DD88(BinkIO *io);
extern int func_0011DDB0(BinkIO *io);
extern void func_0011DDD8(BinkIO *io);
extern void func_0011DE00(void);
extern int func_0011DE20(void *state, int token);
extern void func_0011DE40(void *state, int token);

static inline unsigned int AudioFlags(unsigned int type)
{
    unsigned int flags = 0;

    if (!(type >> 31))
        flags = (type >> 28) & 1;
    return flags;
}

static inline void SetError(const char *message)
{
    char *out = D_00288708;

    while ((*out = *message) != 0) {
        message++;
        out++;
    }
}

static inline void *Allocate(Bink *bink, unsigned int size)
{
    bink->memory += func_00121E88() + size;
    return func_00121DD8(size);
}

static inline unsigned int FindPeakRate(const unsigned int *offsets, int frames, int window, int *peak_frame, int *all_keys)
{
    unsigned int peak = 0;
    unsigned int size;
    int where = 0;
    int keys = 1;
    int i;

    for (i = 0; i < frames - window; i++) {
        size = offsets[i + window] - offsets[i];
        if (size > peak) {
            peak = size;
            where = i;
        }
    }
    if (peak == 0)
        peak = func_00128670(offsets[frames] - offsets[0], window, frames);
    for (i = 0; i < frames; i++) {
        if (!(offsets[i] & 1)) {
            keys = 0;
            break;
        }
    }
    *all_keys = keys;
    *peak_frame = where;
    return peak;
}

static inline void DescribeBuffers(Bink *bink, BinkBuffers *buffers)
{
    buffers->current = 0;
    buffers->frames[0].y.buffer = 0;
    buffers->frames[0].cr.buffer = 0;
    buffers->frames[0].cb.buffer = 0;
    buffers->frames[0].alpha.buffer = 0;
    buffers->width = (bink->decoded_width + 7) & ~7;
    buffers->height = (bink->decoded_height + 7) & ~7;
    buffers->chroma_width = ((bink->decoded_width + 1) / 2 + 7) & ~7;
    buffers->chroma_height = ((bink->decoded_height + 1) / 2 + 7) & ~7;
    buffers->frames[0].y.allocate = 1;
    buffers->frames[0].cr.allocate = 1;
    buffers->frames[0].cb.allocate = 1;
    buffers->frames[0].alpha.allocate = (bink->open_flags & 0x100000) != 0;
    buffers->frames[0].y.pitch = 0;
    buffers->frames[0].cr.pitch = 0;
    buffers->frames[0].cb.pitch = 0;
    buffers->frames[0].alpha.pitch = 0;
    if (bink->all_keys) {
        buffers->count = 1;
    } else {
        buffers->count = 2;
        buffers->frames[1] = buffers->frames[0];
    }
}

Bink *func_001197C8(const char *name, unsigned int flags)
{
    Bink b;
    BinkHeader header;
    BinkBuffers buffers;
    BinkOpenIO open_io = func_00129378;
    Bink *bink;
    unsigned int simulate;
    unsigned int now;
    unsigned int size;
    unsigned int start;
    unsigned int rate;
    unsigned int i;
    int queued;
    int frame;
    int j;

    if (!(flags & 0x4000)) {
        D_001B2D40 = 1;
        D_001B2D48[0] = 0;
    }
    func_001278F8(&b, 0, sizeof(b));
    b.open_time = func_00126F68();
    D_00288708[0] = 0;
    if (flags & 0x4000000) {
        func_001270B0(&header, name, sizeof(header));
    } else {
        if (flags & 0x2000000) {
            if (D_001B2D68)
                open_io = D_001B2D68;
        }
        D_001B2D68 = 0;
        if (!open_io(&b.io, name, flags)) {
            if (D_00288708[0] == 0)
                SetError(D_001FBD70);
            return 0;
        }
        b.io.read_header(&b.io, 0, &header, sizeof(header));
    }
    if ((header.marker != 0x664B4942 && header.marker != 0x674B4942 && header.marker != 0x684B4942
         && header.marker != 0x694B4942) || b.io.failed) {
        SetError(D_001FBD88);
fail:
        if (!(flags & 0x4000000))
            b.io.close(&b.io);
        return 0;
    }
    if (header.frames == 0) {
        SetError(D_001FBDA0);
        goto fail;
    }
    b.width = header.width;
    b.height = header.height;
    b.decoded_width = header.width;
    b.decoded_height = header.height;
    b.mask_pitch = (header.width + 15) / 16;
    b.file_flags = header.flags;
    b.open_flags = (flags & 0x8FFFFFFF) | (header.flags & 0x20000);
    if (!(header.flags & 0x100000))
        b.open_flags &= ~0x100000;
    if (header.marker == 0x664B4942 || header.marker == 0x674B4942)
        b.open_flags |= 0x18000;
    else if (header.marker == 0x684B4942)
        b.open_flags |= 0x8000;
    b.frames = header.frames;
    b.internal_frames = header.internal_frames;
    if ((flags & 0x1000) && D_001B2D34 != -1) {
        b.rate = D_001B2D34;
        b.rate_divisor = D_00288808;
        D_001B2D34 = -1;
    } else {
        b.rate = header.rate;
        b.rate_divisor = header.rate_divisor;
    }
    b.file_rate = header.rate;
    b.file_rate_divisor = header.rate_divisor;
    b.history = (header.rate + header.rate_divisor / 2) / header.rate_divisor;
    b.mask_size = b.mask_pitch * ((b.height + 15) / 16);
    b.mask_limit = b.mask_size / 4;
    b.size = header.size;
    b.tracks = header.tracks;
    b.largest_frame = header.largest_frame;
    if (b.history == 0)
        b.history = 1;
    func_00121C88(&b.mask, b.mask_size + 16);
    func_00121C88(&b.history0, b.history * 4);
    func_00121C88(&b.history1, b.history * 4);
    func_00121C88(&b.history2, b.history * 4);
    func_00121C88(&b.history3, b.history * 4);
    func_00121C88(&b.history4, b.history * 4);
    func_00121C88(&b.history5, b.history * 4);
    func_00121C88(&b.history6, b.history * 4);
    func_00121C88(&b.sounds, D_001B2D40 ? D_001B2D40 * sizeof(BinkSound) : sizeof(BinkSound));
    func_00121C88(&b.playing, D_001B2D40 * 4);
    func_001201C0(b.bundles, (b.width + 15) & ~15);
    func_00121C88(&b.bundles[0], b.bundles[0]);
    func_00121C88(&b.bundles[1], b.bundles[1]);
    func_00121C88(&b.bundles[2], b.bundles[2]);
    func_00121C88(&b.bundles[3], b.bundles[3]);
    func_00121C88(&b.bundles[4], b.bundles[4]);
    func_00121C88(&b.bundles[5], b.bundles[5]);
    func_00121C88(&b.bundles[6], b.bundles[6]);
    func_00121C88(&b.bundles[7], b.bundles[7]);
    func_00121C88(&b.bundles[8], b.bundles[8]);
    if (!(flags & 0x4000000)) {
        func_00121C88(&b.offsets, (b.internal_frames + 1) * 4);
        func_00121C88(&b.track_sizes, b.tracks * 4);
        func_00121C88(&b.track_types, b.tracks * 4);
        func_00121C88(&b.track_ids, b.tracks * 4);
    }
    bink = Allocate(&b, sizeof(Bink));
    if (bink == 0) {
no_memory:
        SetError(D_001FBDD8);
        goto fail;
    }
    func_001270B0(bink, &b, sizeof(Bink));
    bink->history1[0] = 0;
    bink->history2[0] = 0;
    bink->history3[0] = 0;
    bink->history4[0] = 0;
    bink->history5[0] = 0;
    bink->history6[0] = 0;
    bink->io.owner = bink;
    if (flags & 0x4000000) {
        bink->track_sizes = (unsigned int *)(name + sizeof(BinkHeader));
        bink->track_types = (unsigned int *)(name + sizeof(BinkHeader) + bink->tracks * 4);
        bink->track_ids = (int *)(name + sizeof(BinkHeader) + bink->tracks * 8);
        bink->offsets = (unsigned int *)(name + sizeof(BinkHeader) + bink->tracks * 12);
    } else {
        bink->io.read_header(&bink->io, -1, bink->track_sizes, bink->tracks * 4);
        bink->io.read_header(&bink->io, -1, bink->track_types, bink->tracks * 4);
        bink->io.read_header(&bink->io, -1, bink->track_ids, bink->tracks * 4);
        bink->io.read_header(&bink->io, -1, bink->offsets, (bink->internal_frames + 1) * 4);
        if (bink->io.failed) {
            SetError(D_001FBDE8);
            goto fail;
        }
    }
    bink->peak_rate = FindPeakRate(bink->offsets, bink->frames, bink->history, &bink->peak_frame, &bink->all_keys);
    if (!(flags & 0x400)) {
        DescribeBuffers(bink, &buffers);
        queued = 0;
        for (frame = 0; frame < buffers.count; frame++) {
            if (buffers.frames[frame].y.allocate) {
                func_00121C88(&buffers.frames[frame].y.buffer, buffers.width * buffers.height);
                buffers.frames[frame].y.pitch = buffers.width;
                queued = 1;
            }
            if (buffers.frames[frame].cr.allocate) {
                func_00121C88(&buffers.frames[frame].cr.buffer, buffers.chroma_width * buffers.chroma_height);
                buffers.frames[frame].cr.pitch = buffers.chroma_width;
                queued = 1;
            }
            if (buffers.frames[frame].cb.allocate) {
                func_00121C88(&buffers.frames[frame].cb.buffer, buffers.chroma_width * buffers.chroma_height);
                buffers.frames[frame].cb.pitch = buffers.chroma_width;
                queued = 1;
            }
            if (buffers.frames[frame].alpha.allocate) {
                func_00121C88(&buffers.frames[frame].alpha.buffer, buffers.width * buffers.height);
                buffers.frames[frame].alpha.pitch = buffers.width;
                queued = 1;
            }
        }
        for (; frame < 2; frame++) {
            buffers.frames[frame].y.buffer = buffers.frames[frame].cb.buffer = buffers.frames[frame].cr.buffer = 0;
        }
        if (queued) {
            bink->own_buffers = Allocate(bink, sizeof(BinkBuffers));
            if (bink->own_buffers == 0) {
free_bink:
                func_00121F68(bink);
                goto no_memory;
            }
            bink->buffers = bink->own_buffers;
            func_001270B0(bink->buffers, &buffers, sizeof(BinkBuffers));
        }
    }
    if ((flags & 0x1000000) && D_001B2D38 != -1) {
        bink->io_size = D_001B2D38;
        D_001B2D38 = -1;
    } else {
        bink->io_size = bink->peak_rate;
    }
    if ((flags & 0x400000) && D_001B2D3C != -1) {
        simulate = D_001B2D3C;
        D_001B2D3C = -1;
    } else {
        simulate = 0;
    }
    if (flags & 0x4000000) {
        bink->preloaded = (unsigned char *)name + (bink->offsets[0] & ~1);
    } else {
        bink->io_size = bink->io.buffer_size(&bink->io, bink->io_size);
        if (bink->io_size >= bink->size * 9 / 10) {
            flags |= 0x2000;
            bink->open_flags |= 0x2000;
        }
        if (flags & 0x2000) {
            start = (bink->offsets[0] & ~1) - 8;
            size = bink->size - start;
            bink->preloaded = Allocate(bink, size);
            if (bink->preloaded == 0) {
                if (bink->buffers)
                    func_00121F68(bink->buffers);
                goto free_bink;
            }
            bink->io.set_buffer(&bink->io, 0, 0, bink->size + 8, simulate);
            bink->io.read_frame(&bink->io, 0, bink->offsets[0] & ~1, bink->preloaded, size);
            bink->io.close(&bink->io);
            bink->io.working = 0;
        } else {
            func_00121C88(&bink->compressed, bink->largest_frame);
            bink->io_buffer = Allocate(bink, bink->io_size);
            if (bink->io_buffer == 0)
                bink->io_size = 0;
            bink->io.set_buffer(&bink->io, bink->io_buffer, bink->io_size, bink->size + 8, simulate);
        }
    }
    bink->mask[bink->mask_size] = 0;
    bink->frame = -1;
    if (bink->rate)
        bink->late_limit = func_00128670(2000, bink->rate_divisor, bink->rate);
    else
        bink->late_limit = 2000;
    bink->video_on = 1;
    bink->skipped = 0;
    if (bink->playing_count)
        func_00119488(bink);
    bink->last_frame = bink->frame;
    now = func_00126F68();
    if (bink->clock == 0)
        bink->clock = now;
    if (now - bink->clock > 300000) {
        bink->clock = now;
        bink->clock_reset = 1;
    }
    if (bink->preloaded)
        bink->compressed = bink->preloaded;
    else
        bink->io.read_frame(&bink->io, 0, bink->offsets[0] & ~1, bink->compressed,
                            (bink->offsets[1] & ~1) - (bink->offsets[0] & ~1));
    if (bink->playing_count)
        func_00119488(bink);
    bink->frame = 1;
    bink->open_time = func_00126F68() - bink->open_time;
    bink->sounds[0].scale = 0x10000;
    bink->playing_count = 0;
    if (bink->tracks && D_001B2D40) {
        for (i = 0; i < D_001B2D40; i++) {
            for (j = 0; j < bink->tracks; j++) {
                if (bink->track_ids[j] == D_001B2D48[i]) {
                    bink->playing[bink->playing_count++] = j;
                    break;
                }
            }
        }
    }
    D_001B2D48[0] = 0;
    D_001B2D40 = 1;
    i = 0;
    while (i < bink->playing_count) {
        bink->sounds[i].start = 0;
        if (((bink->track_types[bink->playing[i]] >> 31) || ((bink->track_types[bink->playing[i]] >> 28) & 1))
            && D_001B2D24) {
            rate = bink->track_types[bink->playing[i]] & 0xFFFF;
            if (b.rate && b.rate_divisor)
                rate = (int)((float)(int)rate * ((float)(int)b.rate * (float)(int)b.file_rate_divisor
                                                 / ((float)(int)b.rate_divisor * (float)(int)b.file_rate)));
            if (D_001B2D24(&bink->sounds[i], rate, ((bink->track_types[bink->playing[i]] >> 27) & 8) + 8,
                           ((bink->track_types[bink->playing[i]] >> 29) & 1) + 1, bink->open_flags, bink)) {
                if (bink->sounds[i].delay == 0)
                    bink->sounds[i].delay = -1;
                bink->sounds[i].size = (bink->track_sizes[bink->playing[i]] + 255) & ~255;
                bink->sounds[i].start = Allocate(bink, bink->sounds[i].size);
                if (bink->sounds[i].start == 0) {
                    bink->sounds[i].close(&bink->sounds[i]);
                } else {
                    D_001B2D28++;
                    bink->sounds[i].end = bink->sounds[i].start + bink->sounds[i].size;
                    bink->sounds[i].read = bink->sounds[i].write = bink->sounds[i].start;
                    bink->sounds[i].mono = ((bink->track_types[bink->playing[i]] >> 27) & 8) + 8 == 8;
                    bink->sounds[i].prefill = func_00128670(
                        (rate << ((bink->track_types[bink->playing[i]] >> 29) & 1)) * 2,
                        750 - bink->sounds[i].latency, 1000) & ~3;
                    if (bink->sounds[i].prefill > bink->sounds[i].size)
                        bink->sounds[i].prefill = bink->sounds[i].size;
                    bink->sounds[i].decoder = (unsigned int)func_0012B550(
                        bink->track_types[bink->playing[i]] & 0xFFFF,
                        ((bink->track_types[bink->playing[i]] >> 29) & 1) + 1,
                        AudioFlags(bink->track_types[bink->playing[i]]));
                    bink->sounds[i].last_frame = bink->frames - bink->file_rate * 3 / (bink->file_rate_divisor * 4);
                    bink->sounds[i].filled = 0;
                }
            }
        }
        if (bink->sounds[i].scale == 0)
            bink->sounds[i].scale = 0x10000;
        if (bink->sounds[i].start == 0) {
            bink->playing_count--;
            func_001270B0(&bink->playing[i], &bink->playing[i + 1], (bink->playing_count - i) * 4);
        } else {
            i++;
        }
    }
    if (bink->playing_count) {
        bink->sound_on = 1;
        if (bink->sounds[0].threaded == 0) {
            if (D_001B2D30 == 0) {
                D_001B2D30 = func_00121FB8(-13);
                func_00121FF0(D_001B2D30);
            }
            func_00121FC0(D_001B2D30, bink->sound_callback, func_0011DE20, func_0011DE40);
        }
    }
    bink->io.resume_callback = func_0011DDD8;
    bink->io.suspend_callback = func_0011DD88;
    bink->io.try_suspend_callback = func_0011DDB0;
    bink->io.idle_on_callback = func_0011DE00;
    if (bink->preloaded == 0 && !(flags & 0x200000)) {
        while (bink->io.idle(&bink->io))
            ;
    }
    return bink;
}
