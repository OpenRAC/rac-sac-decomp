/* func_0011D6E8 -- 288 bytes.
 *
 * A function of the boot executable at 0x0011D6E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Describes the frame buffers that a movie needs. The luma size is the movie
 * size rounded up to a multiple of 8, the chroma size is half of it, rounded
 * the same way. The first buffer asks for the luma plane, both chroma planes
 * and, when the movie was opened with that flag, an alpha plane, all without
 * memory yet. One buffer is enough when the field at 0x380 is set; otherwise
 * two are wanted and the second is a copy of the first.
 */

typedef struct {
    int allocate;
    void *buffer;
    unsigned int pitch;
} PlanePointers;

typedef struct {
    PlanePointers luma;
    PlanePointers chroma_r;
    PlanePointers chroma_b;
    PlanePointers alpha;
} FramePlanes;

typedef struct {
    int total_frames;                   /* 0x00 */
    unsigned int luma_width;            /* 0x04 */
    unsigned int luma_height;           /* 0x08 */
    unsigned int chroma_width;          /* 0x0c */
    unsigned int chroma_height;         /* 0x10 */
    unsigned int frame;                 /* 0x14 */
    FramePlanes frames[2];              /* 0x18 */
} FrameBuffers;

typedef struct {
    unsigned char fields000[0x20];
    int open_flags;                     /* 0x020 */
    unsigned char fields024[0x218];
    unsigned int expanded_width;        /* 0x23c */
    unsigned int expanded_height;       /* 0x240 */
    unsigned char fields244[0x13c];
    int unk_380;                        /* 0x380 */
} Bink;

void func_0011D6E8(Bink *bink, FrameBuffers *info)
{
    info->frame = 0;
    info->frames[0].luma.buffer = 0;
    info->frames[0].chroma_r.buffer = 0;
    info->frames[0].chroma_b.buffer = 0;
    info->frames[0].alpha.buffer = 0;
    info->luma_width = (bink->expanded_width + 7) & ~7;
    info->luma_height = (bink->expanded_height + 7) & ~7;
    info->chroma_width = ((bink->expanded_width + 1) / 2 + 7) & ~7;
    info->chroma_height = ((bink->expanded_height + 1) / 2 + 7) & ~7;
    info->frames[0].luma.allocate = 1;
    info->frames[0].chroma_r.allocate = 1;
    info->frames[0].chroma_b.allocate = 1;
    info->frames[0].alpha.allocate = (bink->open_flags & 0x100000) != 0;
    info->frames[0].luma.pitch = 0;
    info->frames[0].chroma_r.pitch = 0;
    info->frames[0].chroma_b.pitch = 0;
    info->frames[0].alpha.pitch = 0;
    if (bink->unk_380) {
        info->total_frames = 1;
    } else {
        info->total_frames = 2;
        info->frames[1] = info->frames[0];
    }
}
