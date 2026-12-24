/* RLE_UpdateCompress__FP8RLE_DataUi -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Encodes up to the given number of 128-byte blocks into a run-length stream and
 * returns the encoder's state. The first call writes the header.
 * The finished state has an empty branch, which the retail code tests for as well.
 */

typedef struct RLE_Data {
    int state;                      /* 0x00 */
    unsigned char *src;             /* 0x04 */
    unsigned char *dst;             /* 0x08 */
    unsigned int size;              /* 0x0C */
    int unk_10;                     /* 0x10 */
    unsigned int packedSize;        /* 0x14 */
    unsigned int packedMax;         /* 0x18 */
    int packedLeft;                 /* 0x1C */
    unsigned char failed;           /* 0x20 */
    unsigned int written;           /* 0x24 */
    unsigned int *packedSizeOut;    /* 0x28 */
} RLE_Data;

extern unsigned int RLE_CountRepeats__FPUcUi(unsigned char *src, unsigned int max);
extern unsigned int RLE_CountUniques__FPUcUi(unsigned char *src, unsigned int max);

int RLE_UpdateCompress__FP8RLE_DataUi(RLE_Data *self, unsigned int blocks)
{
    unsigned int done;
    unsigned int limit;

    switch (self->state) {
    case 0: {
        unsigned int size;

        *self->dst++ = 'R';
        *self->dst++ = 'E';
        *self->dst++ = '0';
        *self->dst++ = '0';
        self->packedSize += 4;
        size = self->size;
        *self->dst++ = ((unsigned char *)&size)[0];
        *self->dst++ = ((unsigned char *)&size)[1];
        *self->dst++ = ((unsigned char *)&size)[2];
        *self->dst++ = ((unsigned char *)&size)[3];
        self->packedSizeOut = (unsigned int *)self->dst;
        self->dst += 4;
        self->packedSize += 8;
        self->state = 1;
    }
        /* fall through */
    case 1:
        limit = blocks << 7;
        done = 0;
        while (self->packedSize < self->packedMax && done < limit && self->state == 1 && self->size != 0) {
            unsigned int max = self->size <= 128 ? self->size : 128;
            unsigned int uniques = 0;
            unsigned char value = *self->src;
            unsigned int repeats = RLE_CountRepeats__FPUcUi(self->src, max);

            if (repeats == 0) {
                uniques = RLE_CountUniques__FPUcUi(self->src, max);
            }
            done += repeats + uniques;
            if (repeats != 0) {
                self->src += repeats;
                self->size -= repeats;
                if ((self->packedSize += 2) >= self->packedMax) {
                    self->state = 2;
                    self->failed = 1;
                    break;
                }
                *self->dst++ = (repeats - 1) | 0x80;
                *self->dst++ = value;
            } else {
                unsigned int i;

                if ((self->packedSize += 1 + uniques) >= self->packedMax) {
                    self->state = 2;
                    self->failed = 1;
                    break;
                }
                *self->dst++ = uniques - 1;
                self->size -= uniques;
                for (i = 0; i < uniques; i++) {
                    *self->dst++ = *self->src++;
                }
            }
        }
        if (self->packedSize >= self->packedMax) {
            self->state = 2;
            self->failed = 1;
        } else if (self->size == 0) {
            *self->packedSizeOut = self->packedSize;
            self->state = 2;
        }
        break;
    case 2:
        break;
    }
    return self->state;
}
