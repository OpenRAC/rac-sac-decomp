/* FADEOVERLAYOBJ_Init__FP12tFADEOVERLAY -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a fade overlay object to its default state.
 */

struct tFADEOVERLAY {
    int f00;            /* 0x00 */
    unsigned char f04;  /* 0x04 */
    unsigned char f05;  /* 0x05 */
    char pad_06[2];
    int f08;            /* 0x08 */
    int f0C;            /* 0x0C */
    int f10;            /* 0x10 */
    unsigned char f14;  /* 0x14 */
};

void FADEOVERLAYOBJ_Init__FP12tFADEOVERLAY(struct tFADEOVERLAY *self)
{
    self->f00 = 0x80;
    self->f04 = 0x20;
    self->f05 = 0x20;
    self->f08 = 0;
    self->f0C = 0xFFFFFF;
    self->f10 = 0;
    self->f14 = 0;
}
