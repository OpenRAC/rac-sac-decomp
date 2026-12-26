/* func_00102610 -- 948 bytes.
 *
 * Initialises the loading screen: resets the DMA channels and the graphics
 * hardware, sets the interlaced video mode in the parameters of the graphics
 * library, clears the video memory, uploads the pictures and builds a double
 * buffer of 512x448 frames. Then it fills in the depth range, the viewport, the
 * field of view and the clipping distances and marks the screen as ready. The
 * model is only shown when no level, or level 0, is being loaded.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__10McpLoading.c.
 */

typedef struct {
    unsigned long base : 9;
    unsigned long rest : 55;
} GsBase;

typedef struct {
    unsigned long pmode;            /* 0x00 */
    unsigned long smode2;           /* 0x08 */
    GsBase dispfb;                  /* 0x10 */
    unsigned long display;          /* 0x18 */
    unsigned long bgcolor;          /* 0x20 */
} DisplayEnv;

typedef struct {
    GsBase frame;                   /* 0x00 */
    unsigned long frame_address;    /* 0x08 */
    GsBase zbuf;                    /* 0x10 */
    unsigned long zbuf_address;     /* 0x18 */
    unsigned long other[12];        /* 0x20 */
} DrawEnv;

typedef struct {
    DisplayEnv disp[2];             /* 0x000 */
    unsigned long tag0[2];          /* 0x050 */
    DrawEnv draw0;                  /* 0x060 */
    unsigned long clear0[12];       /* 0x0E0 */
    unsigned long tag1[2];          /* 0x140 */
    DrawEnv draw1;                  /* 0x150 */
    unsigned long clear1[12];       /* 0x1D0 */
} DoubleBuffer;

typedef struct {
    unsigned char ready;            /* 0x000 */
    int has_model;                  /* 0x004 */
    unsigned char buffer;           /* 0x008 */
    unsigned int width;             /* 0x00C */
    unsigned int height;            /* 0x010 */
    int video_mode;                 /* 0x014 */
    unsigned char fade;             /* 0x018 */
    signed char fade_step;          /* 0x019 */
    DoubleBuffer buffers;           /* 0x020 */
    float min_z;                    /* 0x250 */
    float max_z;                    /* 0x254 */
    int min_depth;                  /* 0x258 */
    int max_depth;                  /* 0x25C */
    float center_x;                 /* 0x260 */
    float center_y;                 /* 0x264 */
    int center_x_int;               /* 0x268 */
    int center_y_int;               /* 0x26C */
    float screen_width;             /* 0x270 */
    float screen_height;            /* 0x274 */
    unsigned int offset_x;          /* 0x278 */
    unsigned int offset_y;          /* 0x27C */
    float fov;                      /* 0x280 */
    float aspect;                   /* 0x284 */
    float near_z;                   /* 0x288 */
    float far_z;                    /* 0x28C */
    const void *color;              /* 0x290 */
} Screen;

typedef struct {
    int unk_00;
    int level;                      /* 0x04 */
    char pad_08[0x30];
    unsigned long low : 38;         /* 0x38 */
    unsigned long fade_out : 1;
    unsigned long high : 25;
} SharedState;

typedef struct {
    unsigned int low : 6;
    unsigned int transfer_tag : 1;
    unsigned int high : 25;
} DmaChannel;

typedef struct {
    DmaChannel *channel;
} ChannelRef;

typedef struct {
    short interlace;                /* 0x0 */
    short output_mode;              /* 0x2 */
    short field_mode;               /* 0x4 */
} GraphParam;

extern SharedState D_00206320;
extern ChannelRef D_00206100;       /* GIF */
extern ChannelRef D_00206104;       /* VIF1 */
extern ChannelRef D_00206108;       /* VIF0 */
extern const char D_001AAC28[];

extern int func_00177688(int mode);
extern DmaChannel *sceDmaGetChan(int id);
extern void func_001761F0(void);
extern int func_001781E8(void);
extern int func_00177D68(void);
extern void func_00176A48(int mode);
extern void sceGsResetGraph(short mode, short interlace, short output, short field);
extern GraphParam *func_00176740(void);
extern void func_00101058(void);
extern void func_001017D8(void);
extern void func_00101FA0(void);
extern int func_00176750(DoubleBuffer *buffers, short psm, short w, short h, short ztest,
                         short zpsm, short clear);

void func_00102610(Screen *self)
{
    self->video_mode = 2;
    self->width = 512;
    self->height = 448;
    self->ready = 0;
    self->buffer = 0;
    self->fade = 0;
    self->fade_step = 8;
    D_00206320.fade_out = 0;
    self->has_model = D_00206320.level == -1 || D_00206320.level == 0;
    func_00177688(1);
    D_00206100.channel = sceDmaGetChan(2);
    D_00206100.channel->transfer_tag = 0;
    D_00206108.channel = sceDmaGetChan(0);
    D_00206108.channel->transfer_tag = 1;
    D_00206104.channel = sceDmaGetChan(1);
    D_00206104.channel->transfer_tag = 1;
    func_001761F0();
    func_001781E8();
    func_00177D68();
    func_001761F0();
    func_00176A48(0);
    sceGsResetGraph(1, 1, self->video_mode, 0);
    func_00176740()->interlace = 1;
    func_00176740()->output_mode = self->video_mode;
    func_00176740()->field_mode = 0;
    func_00101058();
    func_001017D8();
    func_00101FA0();
    func_00176750(&self->buffers, 0, self->width, self->height, 3, 0x3A, 1);
    self->buffers.draw0.frame.base = 0x80;
    self->buffers.draw0.zbuf.base = 0x100;
    self->buffers.draw1.frame.base = 0;
    self->buffers.draw1.zbuf.base = 0x100;
    self->buffers.disp[0].dispfb.base = 0;
    self->buffers.disp[1].dispfb.base = 0x80;
    self->min_z = 1.0f;
    self->max_z = 65525.0f;
    self->min_depth = 1;
    self->max_depth = 65525;
    self->center_x = 2048.0f;
    self->center_y = 2048.0f;
    self->center_x_int = 2048;
    self->center_y_int = 2048;
    self->screen_width = (float)self->width;
    self->screen_height = (float)self->height;
    self->offset_x = (4096 - (int)self->screen_width) / 2 << 4;
    self->offset_y = (4096 - (int)self->screen_height) / 2 << 4;
    self->fov = 1.13446f;                    /* 65 degrees */
    self->aspect = (16.0f / 9.0f) / ((float)self->width / (float)self->height);
    self->near_z = 0.1f;
    self->far_z = 500.0f;
    self->color = D_001AAC28;
    self->ready = 1;
}
