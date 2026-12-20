/* __20AglRenderSurfaceBase -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the render surface base: clears the leading words, sets
 * the surface colour to a fixed RGBA value, resets the state flags and
 * returns the object.
 */

struct ApeRGBA {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
};

struct AglRenderSurfaceFlags {
    unsigned int bit0 : 1;
    unsigned int bits12 : 2;
    unsigned int bit3 : 1;
    unsigned int bit4 : 1;
    unsigned int bit5 : 1;
    unsigned int bits678 : 3;
    unsigned int rest : 23;
};

struct AglRenderSurfaceBase {
    unsigned int f00;                   /* 0x00 */
    unsigned int f04;                   /* 0x04 */
    unsigned int f08;                   /* 0x08 */
    unsigned int f0C;                   /* 0x0C */
    struct ApeRGBA color;               /* 0x10 */
    float f14;                          /* 0x14 */
    unsigned char f18;                  /* 0x18 */
    unsigned char pad_19[3];            /* 0x19 */
    unsigned int f1C;                   /* 0x1C */
    unsigned int f20;                   /* 0x20 */
    struct AglRenderSurfaceFlags flags; /* 0x24 */
    unsigned int f28;                   /* 0x28 */
    unsigned int f2C;                   /* 0x2C */
};

extern void Set__7ApeRGBAUcUcUcUc(struct ApeRGBA *self, unsigned char red, unsigned char green,
        unsigned char blue, unsigned char alpha);

void *__20AglRenderSurfaceBase(void *self)
{
    struct AglRenderSurfaceBase *s = (struct AglRenderSurfaceBase *)self;
    struct ApeRGBA tmp;

    s->f00 = 0;
    s->f04 = 0;
    s->f08 = 0;
    s->f0C = 0;
    Set__7ApeRGBAUcUcUcUc(&tmp, 0x40, 0x40, 0x80, 0);
    s->color = tmp;
    s->f20 = 6;
    s->f14 = 1.0f;
    s->f18 = 0;
    s->f1C = 0;
    s->flags.bit0 = 0;
    s->flags.bits12 = 0;
    s->flags.bit3 = 0;
    s->flags.bit4 = 0;
    s->flags.bit5 = 0;
    s->flags.bits678 = 1;
    s->f28 = 0;
    s->f2C = 0;
    return self;
}
