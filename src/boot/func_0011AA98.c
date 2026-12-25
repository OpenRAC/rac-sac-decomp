/* func_0011AA98 -- 1676 bytes.
 *
 * Scales and clips a source rectangle to the decoded frame and converts it to
 * the pixel format in the low four bits of the flags, with or without alpha.
 * It copies every block when the top flag is set or few blocks changed, and
 * only the marked blocks otherwise. When the picture is too late against the
 * sound it asks the decoder to skip a frame and returns 1; it also lets the
 * background reader refill a low buffer first.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkCopyToBufferRect.c.
 */

/* The I/O record is volatile where a background read shares it: the
 * completion handler runs at interrupt time, writes failed, capacity and
 * available, and reads working.
 */
typedef unsigned int U32;

typedef struct {
    unsigned char fields00[0x28];
    void *alpha;
    unsigned char fields2c[4];
} BinkPlane;

typedef struct {
    unsigned char unused00[0x14];
    U32 selected;
    BinkPlane planes[2];
} BinkPlanes;

typedef struct {
    unsigned char unused00[0x6c];
    U32 clock_scale;
} BinkSound;

typedef struct BinkIO BinkIO;
struct BinkIO {
    unsigned char unused00[0x10];
    int (*idle)(BinkIO *);
    unsigned char unused14[0x10];
    U32 synchronous;
    unsigned char unused28[4];
    volatile U32 working;
    unsigned char unused30[0x18];
    volatile U32 capacity;
    volatile U32 available;
};

typedef struct Bink {
    U32 width;
    U32 height;
    unsigned char unused08[0x0c];
    U32 frame_rate;
    U32 frame_rate_div;
    unsigned char unused1c[4];
    U32 open_flags;
    unsigned char unused24[0x94];
    BinkPlanes *planes;
    unsigned char *mask;
    int mask_pitch;
    unsigned char unusedc4[0x10];
    U32 min_io_size;
    unsigned char unusedd8[4];
    U32 paused;
    unsigned char unusede0[8];
    U32 preloaded;
    unsigned char unusedec[4];
    BinkIO io;
    unsigned char unused140[0xb4];
    unsigned char io_callback[0x40];
    unsigned char unused234[8];
    U32 expanded_width;
    U32 expanded_height;
    unsigned char unused244[0x14];
    U32 elapsed_frames;
    unsigned char unused25c[0x0c];
    U32 start_time;
    U32 first_frame;
    U32 late_threshold;
    unsigned char unused274[0x5c];
    U32 blit_flags;
    unsigned char unused2d4[0x0c];
    U32 changed_blocks;
    U32 full_blit_threshold;
    U32 sound_count;
    unsigned char unused2ec[4];
    BinkSound *sound;
    U32 request_skip;
    U32 skipped;
    U32 skipped_count;
    unsigned char unused300[0x24];
    U32 consecutive_late;
    U32 clock_adjust;
    unsigned char unused32c[4];
    U32 timing_state;
} Bink;

extern int D_001B2D2C;
extern int func_00128670(U32, U32, U32);
extern int func_001287A0(U32, U32, int);
extern U32 func_00126F68(void);
extern int func_00121FF8(int, void *);
extern void func_00122010(int, void *);
extern void func_00122030(void);
extern void func_00123540(int);

extern void func_00124888(int, int, int, int, int, int, int, int, int, int);
extern void func_001249C0(int, int, int, int, int, int, int, int, int, int);
extern void func_001248C0(int, int, int, int, int, int, int, int, int, int);
extern void func_00124988(int, int, int, int, int, int, int, int, int, int);
extern void func_001248F8(int, int, int, int, int, int, int, int, int, int, int, int);
extern void func_00124A40(int, int, int, int, int, int, int, int, int, int, int, int);
extern void func_00124940(int, int, int, int, int, int, int, int, int, int, int, int);
extern void func_001249F8(int, int, int, int, int, int, int, int, int, int, int, int);

int func_0011AA98(Bink *video, unsigned char *dest, int pitch, U32 dest_height,
                         U32 dest_x, U32 dest_y, U32 src_x, U32 src_y,
                         U32 width, U32 height, U32 flags)
{
    int result = 0;

    if (!video || !dest || !video->planes)
        return 0;

    src_x = func_00128670(src_x, video->expanded_width, video->width);
    width = func_00128670(width, video->expanded_width, video->width);
    src_y = func_00128670(src_y, video->expanded_height, video->height);
    height = func_00128670(height, video->expanded_height, video->height);
    if (src_x >= video->expanded_width)
        src_x = video->expanded_width;
    if (src_y >= video->expanded_height)
        src_y = video->expanded_height;
    if (src_x + width > video->expanded_width)
        width = video->expanded_width - src_x;
    if (src_y + height > video->expanded_height)
        height = video->expanded_height - src_y;
    if (!width || !height || video->skipped)
        return video->skipped;

    flags |= video->open_flags & 0x70030000;
    video->io.working = 1;
    if (!video->planes->planes[0].alpha)
        flags &= ~0x800;
    func_00123540(flags & 15);

    if (pitch < 0) {
        dest += -pitch * (dest_height - dest_y) + pitch;
        dest_y = 0;
    }

    if (video->sound_count && video->frame_rate && !video->paused) {
        U32 now;
        U32 expected;
        U32 elapsed;

        if (!video->start_time) {
            video->start_time = func_00126F68();
            video->timing_state = 0;
            video->first_frame = video->elapsed_frames - 1;
        }
        now = func_00126F68();
        expected = func_00128670((video->elapsed_frames - video->first_frame) * 1000,
                                video->frame_rate_div, video->frame_rate);
        expected = func_001287A0(expected, video->sound->clock_scale, 16);
        elapsed = now - (video->start_time + video->clock_adjust);
        if (elapsed < expected) {
            video->request_skip = 0;
        } else {
            elapsed -= expected;
            if (elapsed > video->late_threshold) {
                if (++video->consecutive_late >= 4) {
                    video->consecutive_late = 0;
                } else if ((flags & 0x80000) || (video->open_flags & 0x80000)) {
                    result = 1;
                } else {
                    video->skipped_count++;
                    video->io.working = 0;
                    video->skipped = 1;
                    video->request_skip = 1;
                    return 1;
                }
            } else {
                video->consecutive_late = 0;
                video->request_skip = 0;
            }
        }
    }

    if (!video->preloaded && !video->io.synchronous && !(flags & 0x200000)) {
        U32 fill_target = video->min_io_size < video->io.capacity ? video->min_io_size : video->io.capacity;

        fill_target = fill_target * 3 / 4;
        if (video->io.available < fill_target) {
            if (func_00121FF8(D_001B2D2C, video->io_callback)) {
                video->io.idle(&video->io);
                func_00122010(D_001B2D2C, video->io_callback);
            } else if (!(video->open_flags & 0x8000000)) {
                func_00122030();
            }
        }
    }
    video->blit_flags = flags;

    if ((int)flags < 0) {
copy_all:
        switch (flags & 15) {
        case 5:
            if (video->planes->planes[0].alpha) {
                func_001249C0((int)dest, dest_x, dest_y, pitch, (int)&video->planes->planes[video->planes->selected],
                            src_x, src_y, width, height, flags);
                break;
            }
        case 3:
            func_00124888((int)dest, dest_x, dest_y, pitch, (int)&video->planes->planes[video->planes->selected],
                            src_x, src_y, width, height, flags);
            break;
        case 8:
            if (video->planes->planes[0].alpha) {
                func_00124988((int)dest, dest_x, dest_y, pitch, (int)&video->planes->planes[video->planes->selected],
                            src_x, src_y, width, height, flags);
                break;
            }
        case 9:
            func_001248C0((int)dest, dest_x, dest_y, pitch, (int)&video->planes->planes[video->planes->selected],
                            src_x, src_y, width, height, flags);
            break;
        }
    } else {
        if (video->changed_blocks < video->full_blit_threshold)
            goto copy_all;
        switch (flags & 15) {
        case 5:
            if (video->planes->planes[0].alpha) {
                func_00124A40((int)dest, dest_x, dest_y, pitch, (int)video->mask, video->mask_pitch,
                                 (int)&video->planes->planes[video->planes->selected], src_x, src_y, width, height, flags);
                break;
            }
        case 3:
            func_001248F8((int)dest, dest_x, dest_y, pitch, (int)video->mask, video->mask_pitch,
                                 (int)&video->planes->planes[video->planes->selected], src_x, src_y, width, height, flags);
            break;
        case 8:
            if (video->planes->planes[0].alpha) {
                func_001249F8((int)dest, dest_x, dest_y, pitch, (int)video->mask, video->mask_pitch,
                                 (int)&video->planes->planes[video->planes->selected], src_x, src_y, width, height, flags);
                break;
            }
        case 9:
            func_00124940((int)dest, dest_x, dest_y, pitch, (int)video->mask, video->mask_pitch,
                                 (int)&video->planes->planes[video->planes->selected], src_x, src_y, width, height, flags);
            break;
        }
    }
    video->io.working = 0;
    return result;
}
