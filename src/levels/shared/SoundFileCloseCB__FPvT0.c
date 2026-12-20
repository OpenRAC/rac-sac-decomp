/* SoundFileCloseCB__FPvT0 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the sound file through its virtual close operation; returns 0, or
 * 0x25 when no file was given.
 */

struct FileVtable {
    unsigned char prefix[0x10];
    short adjustment;           /* 0x10 */
    int (*close)(void *file);   /* 0x14 */
};

struct ApeFile {
    unsigned char prefix[0x110];
    const struct FileVtable *vtable; /* 0x110 */
};

int SoundFileCloseCB__FPvT0(void *handle, void *user)
{
    struct ApeFile *file = handle;
    int result = 0;

    if (file != 0) {
        const struct FileVtable *vtable = file->vtable;

        vtable->close((unsigned char *)file + vtable->adjustment);
    } else {
        result = 0x25;
    }
    return result;
}
