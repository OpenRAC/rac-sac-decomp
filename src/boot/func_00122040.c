/* func_00122040 -- 464 bytes.
 *
 * Prepares one color conversion of a video frame. It stores the row pitch in
 * S, swaps the red with the blue table and the two green tables when flag
 * 0x10000 asks for another order than the last call, stores the converter
 * functions of the pixel format, and derives the column group width and mask
 * from the larger of the two shifts of the format. It returns through
 * row_advance the bytes from the end of one converted row to the next one.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAB610.c.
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
extern int D_001B6840[4][256];

extern int D_001B7870;
extern void (*yuv_row_00288910)(unsigned int x, unsigned int width);
extern unsigned int (*yuv_edge_00288914)(unsigned int width, unsigned int x);
extern unsigned int yuv_width_00288918;
extern unsigned int yuv_group_mask_0028891C;
extern unsigned int yuv_column_shift_00288920;
extern int D_00288924;
extern void (*yuv_even_00288928)(unsigned int groups);
extern void (*yuv_odd_blocks_0028892C)(unsigned int groups);

static inline void swap_table(int *a, int *b)
{
    int n = 256;

    do {
        int t = *a;

        *a++ = *b;
        *b++ = t;
    } while (--n);
}

void func_00122040(unsigned int flags, const int *pitch, unsigned int width, unsigned int height,
                   const YuvFormat *format, int *row_advance)
{
    D_00288924 = 0;
    D_001B6800.pitch = *pitch;
    if (flags & 0x10000) {
        if (D_001B7870 != 1) {
            D_001B7870 = 1;
            swap_table(D_001B6840[3], D_001B6840[0]);
            swap_table(D_001B6840[1], D_001B6840[2]);
        }
    } else {
        if (D_001B7870 != 0) {
            D_001B7870 = 0;
            swap_table(D_001B6840[3], D_001B6840[0]);
            swap_table(D_001B6840[1], D_001B6840[2]);
        }
    }

    *row_advance = *pitch - width * format->pixel_bytes;
    yuv_row_00288910 = format->single_row;
    yuv_edge_00288914 = format->edge_columns;
    yuv_even_00288928 = format->even_blocks;
    yuv_odd_blocks_0028892C = format->odd_blocks;
    yuv_column_shift_00288920 = format->even_shift > format->odd_shift ? format->even_shift : format->odd_shift;
    yuv_width_00288918 = 1 << yuv_column_shift_00288920;
    yuv_group_mask_0028891C = yuv_width_00288918 - 1;
}
