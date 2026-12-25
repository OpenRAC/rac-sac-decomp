/* func_00122210 -- 1340 bytes.
 *
 * Converts one rectangle of a video frame to a packed pixel format. It
 * computes the start addresses in the destination and in the luma, chroma and
 * alpha planes, handles an odd first row and an odd last row with the single
 * row function, and converts all other rows in pairs: first the columns up to
 * a group boundary, then groups of four columns, then the rest. Flag 0x10000
 * swaps the chroma planes and flag 0x800 swaps luma and alpha.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAB7E0.c.
 */

typedef struct {
    unsigned int pixel_bytes;
    unsigned int even_shift;
    void (*even_blocks)(unsigned int groups);
    unsigned int odd_shift;
    void (*odd_blocks)(unsigned int groups);
    void (*single_row)(unsigned int x, unsigned int width);
    unsigned int (*edge_columns)(unsigned int width, unsigned int x);
} YuvFormat;

typedef struct {
    int state;
    void *data;
    int pitch;
} YuvPlane;

typedef struct {
    unsigned char *dest;
    unsigned char *dest_next;
    unsigned char *luma;
    unsigned char *luma_next;
    unsigned char *cr;
    unsigned char *cb;
    unsigned char *alpha;
    unsigned char *alpha_next;
    int pitch;
    unsigned char *dest_start;
} YuvState;

extern YuvState D_001B6800;
extern void (*D_00288910)(unsigned int x, unsigned int width);
extern unsigned int (*D_00288914)(unsigned int width, unsigned int x);
extern unsigned int D_0028891C;
extern void (*D_00288928)(unsigned int groups);
extern void (*D_0028892C)(unsigned int groups);

extern void func_00122040(unsigned int flags, const int *pitch, unsigned int width, unsigned int height,
                          const YuvFormat *format, int *row_advance);

void func_00122210(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                   const YuvPlane *planes, unsigned int src_x, unsigned int src_y, unsigned int width,
                   unsigned int height, unsigned int flags, const YuvFormat *format)
{
    int dest_advance;
    int luma_advance, alpha_advance, cr_advance, cb_advance;
    int luma_pitch, alpha_pitch, cr_pitch, cb_pitch;
    int row, last;
    unsigned int first;
    int odd_x;
    int dest_pitch = pitch;

    luma_pitch = planes[0].pitch;
    alpha_pitch = planes[0].pitch;
    cr_pitch = planes[2].pitch;
    cb_pitch = planes[1].pitch;

    if ((flags & 0x70000000) == 0x60000000) {
        luma_pitch *= 2;
        alpha_pitch *= 2;
        src_y >>= 1;
        height >>= 1;
        cr_pitch *= 2;
        pitch = dest_pitch * 2;
        cb_pitch *= 2;
    }

    /* Move the start to a word boundary; the pixels skipped are added to the column. */
    D_001B6800.dest_start = (unsigned char *)dest;
    if (format->pixel_bytes == 2) {
        if ((dest & 3) == 2) {
            dest &= 0xFFFFFFFC;
            dest_x += 1;
        }
    } else if (format->pixel_bytes == 3) {
        if (((dest - 3) & 3) == 0) {
            dest -= 3;
            dest_x += 1;
        } else if (((dest - 6) & 3) == 0) {
            dest -= 6;
            dest_x += 2;
        } else if (((dest - 9) & 3) == 0) {
            dest -= 9;
            dest_x += 3;
        }
    }

    D_001B6800.dest = (unsigned char *)dest + (dest_y * dest_pitch + dest_x * format->pixel_bytes);
    if ((flags & 0x70000000) == 0x20000000 || (flags & 0x70000000) == 0x50000000)
        pitch *= 2;
    func_00122040(flags, &pitch, width, height, format, &dest_advance);
    D_001B6800.dest_next = D_001B6800.dest + pitch;

    /* The luma and alpha planes trade places when the caller asks for the alpha image. */
    if (flags & 0x800) {
        int t = luma_pitch;

        D_001B6800.luma = planes[3].data;
        luma_pitch = alpha_pitch;
        D_001B6800.alpha = planes[0].data;
        alpha_pitch = t;
    } else {
        D_001B6800.luma = planes[0].data;
        D_001B6800.alpha = planes[3].data;
    }
    D_001B6800.luma = D_001B6800.luma + src_x + src_y * luma_pitch;
    D_001B6800.alpha = D_001B6800.alpha + src_x + src_y * alpha_pitch;
    D_001B6800.luma_next = D_001B6800.luma + luma_pitch;
    D_001B6800.alpha_next = D_001B6800.alpha + alpha_pitch;

    if (flags & 0x10000) {
        int t = cr_pitch;

        cr_pitch = cb_pitch;
        cb_pitch = t;
        D_001B6800.cr = planes[1].data;
        D_001B6800.cb = planes[2].data;
    } else {
        D_001B6800.cr = planes[2].data;
        D_001B6800.cb = planes[1].data;
    }
    D_001B6800.cr = D_001B6800.cr + (src_x >> 1) + (src_y >> 1) * cr_pitch;
    D_001B6800.cb = D_001B6800.cb + (src_x >> 1) + (src_y >> 1) * cb_pitch;

    luma_advance = luma_pitch - width;
    alpha_advance = alpha_pitch - width;
    cr_advance = cr_pitch - (width >> 1);
    cb_advance = cb_pitch - (width >> 1);
    odd_x = src_x & 1;
    if ((width & 1) && odd_x) {
        --cr_advance;
        --cb_advance;
    }

    row = src_y;
    last = src_y + height - 1;
    if ((row & 1) && row <= last) {
        ++row;
        D_00288910(src_x, width);
        D_001B6800.luma += luma_advance;
        D_001B6800.alpha += alpha_advance;
        D_001B6800.luma_next = D_001B6800.luma + luma_pitch;
        D_001B6800.alpha_next = D_001B6800.alpha + alpha_pitch;
        D_001B6800.cr += cr_advance;
        D_001B6800.cb += cb_advance;
        D_001B6800.dest += dest_advance;
        D_001B6800.dest_next = D_001B6800.dest + pitch;
    }

    /* Columns up to the next group of four destination pixels. */
    first = (4 - (dest_x & 3)) & 3;
    if (width < first)
        first = width;
    while (row < last) {
        unsigned int columns = width;
        unsigned int x = src_x;
        unsigned int groups;
        unsigned int rest;

        if (first) {
            columns -= first;
            x = D_00288914(first, src_x);
        }
        rest = columns;
        groups = (columns & ~D_0028891C) >> 2;
        rest -= groups * 4;
        if (groups) {
            if (x & 1)
                D_0028892C(groups);
            else
                D_00288928(groups);
        }
        x += groups * 4;
        if (rest)
            D_00288914(rest, x);
        row += 2;
        D_001B6800.luma = D_001B6800.luma_next + luma_advance;
        D_001B6800.luma_next = D_001B6800.luma + luma_pitch;
        D_001B6800.alpha = D_001B6800.alpha_next + alpha_advance;
        D_001B6800.dest = D_001B6800.dest_next + dest_advance;
        D_001B6800.alpha_next = D_001B6800.alpha + alpha_pitch;
        D_001B6800.dest_next = D_001B6800.dest + pitch;
        D_001B6800.cr += cr_advance;
        D_001B6800.cb += cb_advance;
    }
    if (row <= last)
        D_00288910(src_x, width);
}
