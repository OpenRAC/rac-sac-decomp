/* RLE_InitCompress__FP8RLE_DataPUcT1Uil -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a run-length compression state for a source and destination buffer.
 */

struct RLE_Data {
    int f00;                    /* 0x00 */
    unsigned char *src;         /* 0x04 */
    unsigned char *dst;         /* 0x08 */
    unsigned int size;          /* 0x0C */
    char pad_10[4];             /* 0x10 */
    int f14;                    /* 0x14 */
    int f18;                    /* 0x18 */
    int f1C;                    /* 0x1C */
    unsigned char f20;          /* 0x20 */
    char pad_21[3];             /* 0x21 */
    int f24;                    /* 0x24 */
    int f28;                    /* 0x28 */
    int f2C;                    /* 0x2C */
};

void RLE_InitCompress__FP8RLE_DataPUcT1Uil(struct RLE_Data *self, unsigned char *src, unsigned char *dst,
                                           unsigned int size, long param)
{
    self->src = src;
    self->dst = dst;
    self->size = size;
    self->f18 = param;
    self->f00 = 0;
    self->f14 = 0;
    self->f2C = 0;
    self->f28 = 0;
    self->f20 = 0;
    self->f1C = 0;
    self->f24 = 0;
}
