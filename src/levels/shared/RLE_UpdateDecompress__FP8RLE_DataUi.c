/* RLE_UpdateDecompress__FP8RLE_DataUi -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decodes up to the given number of 128-byte blocks of a run-length stream and
 * returns the decoder's state. The first call checks the header.
 *
 * The retail code tests the run length for zero before both copy loops although
 * it is always at least 1, and checks and records a failure of the loop again
 * after it.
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

static __inline__ int IsHeader(const unsigned char *src)
{
    int valid = 1;

    if (src[0] != 'R')
        valid = 0;
    if (src[1] != 'E')
        valid = 0;
    if (src[2] != '0')
        valid = 0;
    if (src[3] != '0')
        valid = 0;
    return valid;
}

int RLE_UpdateDecompress__FP8RLE_DataUi(RLE_Data *self, unsigned int blocks)
{
    unsigned int done;
    unsigned int limit;

    switch (self->state) {
    case 0:
        if (IsHeader(self->src)) {
            self->src += 4;
            self->size = *(unsigned int *)self->src;
            self->src += 4;
            self->state = 1;
            self->packedLeft = *(int *)self->src - 12;
            self->src += 4;
        } else {
            self->failed = 1;
            self->state = 2;
        }
        /* fall through */
    case 1:
        limit = blocks << 7;
        done = 0;
        while (self->packedLeft > 0 && done < limit && self->state == 1) {
            unsigned char control = *self->src++;
            unsigned int count;

            self->packedLeft--;
            if (self->packedLeft < 0) {
                self->failed = 1;
                self->state = 2;
                break;
            }
            count = (control & 0x7F) + 1;
            if (control & 0x80) {
                unsigned char value;
                unsigned int left;

                self->packedLeft--;
                if (self->packedLeft < 0) {
                    self->failed = 1;
                    self->state = 2;
                    break;
                }
                value = *self->src++;
                self->written += count;
                if (self->written > self->size) {
                    self->failed = 1;
                    self->state = 2;
                    break;
                }
                if (count != 0) {
                    left = count;
                    do {
                        *self->dst++ = value;
                    } while (--left != 0);
                }
            } else {
                unsigned int left;

                self->packedLeft -= count;
                if (self->packedLeft < 0) {
                    self->failed = 1;
                    self->state = 2;
                    break;
                }
                self->written += count;
                if (self->written > self->size) {
                    self->failed = 1;
                    self->state = 2;
                    break;
                }
                if (count != 0) {
                    left = count;
                    do {
                        *self->dst++ = *self->src++;
                    } while (--left != 0);
                }
            }
            done++;
            done += count;
            if (self->packedLeft == 0) {
                self->state = 2;
            }
        }
        if (self->packedLeft < 0) {
            self->failed = 1;
            self->state = 2;
        }
        if (self->written > self->size) {
            self->failed = 1;
            self->state = 2;
        }
        break;
    case 2:
        break;
    }
    return self->state;
}
