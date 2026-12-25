/* HIT_fread__FPvUiUiPi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads count items of a size through the file's virtual method and returns the
 * number of whole items.
 */

typedef struct HIT_File HIT_File;

typedef struct HIT_FileVtbl {
    char pad_00[0x18];
    short readDelta;             /* 0x18 */
    short readIndex;
    unsigned int (*read)(void *self, void *buffer, unsigned int bytes, int flags); /* 0x1C */
} HIT_FileVtbl;

struct HIT_File {
    char pad_000[0x110];
    HIT_FileVtbl *vtbl;         /* 0x110 */
};

unsigned int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file)
{
    HIT_File *self = (HIT_File *)file;

    return self->vtbl->read((char *)self + self->vtbl->readDelta, buffer, size * count, 0) / size;
}
