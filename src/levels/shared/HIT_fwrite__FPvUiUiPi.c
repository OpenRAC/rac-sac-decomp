/* HIT_fwrite__FPvUiUiPi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes count items of a size through the file's virtual method and returns the
 * number of whole items.
 */

typedef struct HIT_File HIT_File;

typedef struct HIT_FileVtbl {
    char pad_00[0x20];
    short writeDelta;            /* 0x20 */
    short writeIndex;
    unsigned int (*write)(void *self, const void *buffer, unsigned int bytes, int flags); /* 0x24 */
} HIT_FileVtbl;

struct HIT_File {
    char pad_000[0x110];
    HIT_FileVtbl *vtbl;         /* 0x110 */
};

unsigned int HIT_fwrite__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file)
{
    HIT_File *self = (HIT_File *)file;

    return self->vtbl->write((char *)self + self->vtbl->writeDelta, buffer, size * count, 0) / size;
}
