/* func_00176750 -- 664 bytes.
 *
 * A function of the boot executable at 0x00176750; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a double buffer for one picture format and size: two display
 * environments, two drawing environments and, when clearing is asked for, two
 * clear packets for a screen centered at 2048. Each drawing packet gets a tag
 * of 8 or 14 register pairs. In noninterlaced mode, or in interlaced frame
 * mode, the first drawing buffer and the second display buffer are moved
 * to half the depth buffer address, which is the start of the second frame.
 * The retail code narrows that page to a short for the display buffer only,
 * although the field keeps just nine bits of it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceGsSetDefDBuff.c.
 */

typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

/* Aligned to 8 bytes: the retail code tests two of the modes with one 64-bit load. */
struct GsGParam {
    short interMode;               /* 0 noninterlaced, 1 interlaced */
    short outMode;
    short ffMode;                  /* 0 field, 1 frame */
    short version;
    int (*vsyncFunction)(int);
    int vsyncId;
} __attribute__((aligned(8)));

union GsFramebuffer {
    unsigned long word;
    struct {
        unsigned int page : 9;
        unsigned int rest : 23;
        unsigned int high;
    } fields;
};

struct GsDispEnv {
    unsigned long pmode;
    unsigned long smode2;
    union GsFramebuffer dispfb;
    unsigned long display;
    unsigned long bgcolor;
};

struct GsDrawEnv1 {
    union GsFramebuffer frame1;
    unsigned long frame1addr;
    unsigned long zbuf1;
    unsigned long zbuf1addr;
    unsigned long xyoffset1;
    unsigned long xyoffset1addr;
    unsigned long scissor1;
    unsigned long scissor1addr;
    unsigned long prmodecont;
    unsigned long prmodecontaddr;
    unsigned long colclamp;
    unsigned long colclampaddr;
    unsigned long dthe;
    unsigned long dtheaddr;
    unsigned long test1;
    unsigned long test1addr;
};

struct GsClearEnv {
    unsigned long registers[12];
};

union GifTag {
    Quadword raw;
    struct {
        unsigned long loops : 15;
        unsigned long end : 1;
        unsigned long reserved : 44;
        unsigned long register_count : 4;
        unsigned long register_id : 4;
        unsigned long unused : 60;
    } bits;
};

struct GsDoubleBuffer {
    struct GsDispEnv display[2];
    struct {
        union GifTag tag;
        struct GsDrawEnv1 draw;
        struct GsClearEnv clear;
    } packet[2];
};

extern struct GsGParam *func_00176740(void);
extern void func_00176C30(struct GsDispEnv *disp, short psm, short width,
                              short height, short x, short y);
extern int func_00177130(struct GsDrawEnv1 *draw, short psm, short width,
                             short height, short ztest, short zpsm);
extern int func_00177318(struct GsClearEnv *clear, short ztest,
                           short x, short y, short width, short height,
                           unsigned char r, unsigned char g, unsigned char b,
                           unsigned char a, unsigned int z);
extern short func_00177068(short psm, short width, short height);

void func_00176750(struct GsDoubleBuffer *buffer, short psm, short width,
                     short height, short ztest, short zpsm, short clear)
{
    struct GsGParam *parameters = func_00176740();
    short x;
    short y;
    int page;

    func_00176C30(&buffer->display[0], psm, width, height, 0, 0);
    func_00176C30(&buffer->display[1], psm, width, height, 0, 0);
    func_00177130(&buffer->packet[0].draw, psm, width, height, ztest, zpsm);
    func_00177130(&buffer->packet[1].draw, psm, width, height, ztest, zpsm);
    if (clear != 0) {
        x = 2048 - (width >> 1);
        y = 2048 - (height >> 1);
        func_00177318(&buffer->packet[0].clear, ztest, x, y, width, height,
                         0, 0, 0, 0, 0);
        func_00177318(&buffer->packet[1].clear, ztest, x, y, width, height,
                         0, 0, 0, 0, 0);
    }

    buffer->packet[0].tag.raw = 0;
    buffer->packet[1].tag.raw = 0;
    buffer->packet[0].tag.bits.loops = clear ? 14 : 8;
    buffer->packet[0].tag.bits.end = 1;
    buffer->packet[0].tag.bits.register_count = 1;
    buffer->packet[0].tag.bits.register_id = 14;
    buffer->packet[1].tag.bits.loops = clear ? 14 : 8;
    buffer->packet[1].tag.bits.end = 1;
    buffer->packet[1].tag.bits.register_count = 1;
    buffer->packet[1].tag.bits.register_id = 14;

    page = func_00177068(psm, width, height);
    if ((parameters->interMode == 1 && parameters->ffMode == 1) ||
        parameters->interMode == 0) {
        int half = page >> 1;

        buffer->display[1].dispfb.fields.page = (short)half;
        buffer->packet[0].draw.frame1.fields.page = half;
    }
}
