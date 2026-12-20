/* RLE_InitDecompress__FP8RLE_DataPUcT1l -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a run-length decoder state for a new source and destination buffer.
 */

typedef struct RLE_Data {
    int field_00;               /* 0x00 */
    unsigned char *src;         /* 0x04 */
    unsigned char *dst;         /* 0x08 */
    int field_0C;               /* 0x0C */
    int pad_10;
    int field_14;               /* 0x14 */
    int size;                   /* 0x18 */
    int field_1C;               /* 0x1C */
    unsigned char field_20;     /* 0x20 */
    char pad_21[3];
    int field_24;               /* 0x24 */
    unsigned char *data;        /* 0x28 */
    int field_2C;               /* 0x2C */
} RLE_Data;

void RLE_InitDecompress__FP8RLE_DataPUcT1l(RLE_Data *rle, unsigned char *src, unsigned char *dst, long size)
{
    rle->field_24 = 0;
    rle->field_00 = 0;
    rle->field_0C = 0;
    rle->src = src;
    rle->field_14 = 0;
    rle->field_20 = 0;
    rle->field_1C = 0;
    rle->field_2C = 1;
    rle->data = src + 8;
    rle->size = size;
    rle->dst = dst;
}
