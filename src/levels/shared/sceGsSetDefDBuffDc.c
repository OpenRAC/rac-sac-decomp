/* sceGsSetDefDBuffDc -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a double buffer that serves both drawing contexts: two display
 * environments, two drawing environments per packet and the clear packets.
 * The page of the display is narrowed to 16 bits before it is masked to 9, as
 * the game does.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/sceGsSetDefDBuff.c.
 */

typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

struct GsGParam {
    short interMode;
    short outMode;
    short ffMode;
    short version;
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
        struct GsDrawEnv1 draw;     /* first drawing context */
        struct GsDrawEnv1 draw2;    /* second drawing context */
        struct GsClearEnv clear;
    } packet[2];
};

extern struct GsGParam *sceGsGetGParam(void);
extern void sceGsSetDefDispEnv(struct GsDispEnv *disp, short psm, short width,
                              short height, short x, short y);
extern int sceGsSetDefDrawEnv(struct GsDrawEnv1 *draw, short psm, short width,
                             short height, short ztest, short zpsm);
extern int sceGsSetDefDrawEnv2(struct GsDrawEnv1 *draw, short psm, short width,
                             short height, short ztest, short zpsm);
extern int sceGsSetDefClear(struct GsClearEnv *clear, short ztest,
                           short x, short y, short width, short height,
                           unsigned char r, unsigned char g, unsigned char b,
                           unsigned char a, unsigned int z);
extern short sceGszbufaddr(short psm, short width, short height);

void sceGsSetDefDBuffDc(struct GsDoubleBuffer *buffer, short psm, short width,
                     short height, short ztest, short zpsm, short clear)
{
    struct GsGParam *parameters = sceGsGetGParam();
    short x;
    short y;
    int page;

    sceGsSetDefDispEnv(&buffer->display[0], psm, width, height, 0, 0);
    sceGsSetDefDispEnv(&buffer->display[1], psm, width, height, 0, 0);
    sceGsSetDefDrawEnv(&buffer->packet[0].draw, psm, width, height, ztest, zpsm);
    sceGsSetDefDrawEnv2(&buffer->packet[0].draw2, psm, width, height, ztest, zpsm);
    sceGsSetDefDrawEnv(&buffer->packet[1].draw, psm, width, height, ztest, zpsm);
    sceGsSetDefDrawEnv2(&buffer->packet[1].draw2, psm, width, height, ztest, zpsm);
    if (clear != 0) {
        x = 2048 - (width >> 1);
        y = 2048 - (height >> 1);
        sceGsSetDefClear(&buffer->packet[0].clear, ztest, x, y, width, height,
                         0, 0, 0, 0, 0);
        sceGsSetDefClear(&buffer->packet[1].clear, ztest, x, y, width, height,
                         0, 0, 0, 0, 0);
    }

    buffer->packet[0].tag.raw = 0;
    buffer->packet[1].tag.raw = 0;
    buffer->packet[0].tag.bits.loops = clear ? 22 : 16;
    buffer->packet[0].tag.bits.end = 1;
    buffer->packet[0].tag.bits.register_count = 1;
    buffer->packet[0].tag.bits.register_id = 14;
    buffer->packet[1].tag.bits.loops = clear ? 22 : 16;
    buffer->packet[1].tag.bits.end = 1;
    buffer->packet[1].tag.bits.register_count = 1;
    buffer->packet[1].tag.bits.register_id = 14;

    page = sceGszbufaddr(psm, width, height);
    if ((parameters->interMode == 1 && parameters->ffMode == 1) || parameters->interMode == 0) {
        int half = page >> 1;

        buffer->display[1].dispfb.fields.page = (short)half;
        buffer->packet[0].draw.frame1.fields.page = half;
        buffer->packet[0].draw2.frame1.fields.page = half;
    }
}
