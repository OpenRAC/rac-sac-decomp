/* __21AglStencilShadowsBase -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the stencil shadow base: clears the leading words, installs
 * the vtable, sets the shadow colour to opaque grey and the two float
 * parameters, and returns the object.
 */

struct AglStencilShadowsBase {
    unsigned int f00;            /* 0x00 */
    unsigned int f04;            /* 0x04 */
    unsigned int f08;            /* 0x08 */
    unsigned int f0C;            /* 0x0C */
    unsigned char pad_10[0x20];  /* 0x10 */
    unsigned int f30;            /* 0x30 */
    unsigned char color[4];      /* 0x34 ApeRGBA */
    float f38;                   /* 0x38 */
    float f3C;                   /* 0x3C */
    unsigned char f40;           /* 0x40 */
    unsigned char pad_41[0x07];  /* 0x41 */
    void *vtbl;                  /* 0x48 */
};

extern char _vt$21AglStencilShadowsBase[];
extern void Set__7ApeRGBAUcUcUcUc(void *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);

void *__21AglStencilShadowsBase(void *self)
{
    struct AglStencilShadowsBase *s = (struct AglStencilShadowsBase *)self;

    s->f00 = 0;
    s->f04 = 0;
    s->f08 = 0;
    s->f30 = 0;
    s->vtbl = _vt$21AglStencilShadowsBase;
    s->f0C = 0x10000000;
    Set__7ApeRGBAUcUcUcUc(s->color, 0xCC, 0xCC, 0xCC, 0xFF);
    s->f38 = 1.0f;
    s->f3C = 5.0f;
    s->f40 = 1;
    return self;
}
