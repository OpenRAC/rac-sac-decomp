/* LOCDBASE_Init__FP14tLOCDBASE_DATAPUcUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the locale database record when the pointer argument is suitably
 * aligned, then stores the two trailing arguments; returns 1 on success.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/FRONTEND_01F700.c.
 */

typedef struct {
    char pad_00[0x38];
    unsigned char *ptr_38;
    char pad_3C[4];
    unsigned int w_40;
} tLOCDBASE_DATA;

void *memset(void *, int, unsigned int);

int LOCDBASE_Init__FP14tLOCDBASE_DATAPUcUi(tLOCDBASE_DATA *self, unsigned char *ptr,
                                           unsigned int value) {
    if ((unsigned int)ptr & 0xF) {
        return 0;
    }
    memset(self, 0, 0x44);
    self->ptr_38 = ptr;
    self->w_40 = value;
    return 1;
}
