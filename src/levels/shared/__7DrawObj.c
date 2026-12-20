/* __7DrawObj -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the draw object: clears the header words and the flag
 * bits, sets the default colour and the byte at offset 0x1E.
 */

typedef struct { unsigned char c[4]; } APERGBA;

extern APERGBA _12ApeRGBAConst$WHITE;

struct DrawObj {
    int w00;                 /* 0x00 */
    int w04;                 /* 0x04 */
    APERGBA color;           /* 0x08 */
    int w0C;                 /* 0x0C */
    int w10;                 /* 0x10 */
    short h14;               /* 0x14 */
    unsigned char pad_16[2]; /* 0x16 */
    int w18;                 /* 0x18 */
    unsigned char pad_1C;    /* 0x1C */
    unsigned char b1D;       /* 0x1D */
    unsigned char b1E;       /* 0x1E */
    unsigned char b1F;       /* 0x1F */
    struct {
        unsigned int f0 : 1;
        unsigned int f1 : 1;
        unsigned int f2 : 1;
        unsigned int f3 : 1;
        unsigned int f4 : 1;
        unsigned int f5 : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                 /* 0x20 */
};

void *__7DrawObj(struct DrawObj *self)
{
    self->w00 = 0;
    self->w04 = 0;
    self->color = _12ApeRGBAConst$WHITE;
    self->flags.f0 = 0;
    self->flags.f1 = 0;
    self->flags.f2 = 0;
    self->b1E = 3;
    self->flags.f3 = 0;
    self->w0C = 0;
    self->flags.f4 = 0;
    self->w10 = 0;
    self->flags.f5 = 0;
    self->h14 = 0;
    self->flags.f6 = 0;
    self->w18 = 0;
    self->b1D = 0;
    self->b1F = 0;
    return self;
}
