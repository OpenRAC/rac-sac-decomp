/* SoundFileReadCB__FPvT0UiPUiT0 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads from the sound file through its virtual read operation; returns 0
 * when the whole request was read, 0x16 on a short read, and 0x25 when no
 * file was given.
 */

struct FileVtable {
    unsigned char prefix[0x18];
    short adjustment;           /* 0x18 */
    unsigned int (*read)(void *file, void *buffer, unsigned int size, int flags); /* 0x1C */
};

struct ApeFile {
    unsigned char prefix[0x110];
    const struct FileVtable *vtable; /* 0x110 */
};

int SoundFileReadCB__FPvT0UiPUiT0(void *handle, void *buffer, unsigned int size,
                                  unsigned int *bytesRead, void *user)
{
    struct ApeFile *file = handle;
    int result;

    if (file != 0) {
        if (bytesRead != 0) {
            const struct FileVtable *vtable = file->vtable;

            *bytesRead = vtable->read((unsigned char *)file + vtable->adjustment, buffer, size, 0);
        }
        result = 0x16;
        if (*bytesRead == size)
            result = 0;
    } else {
        result = 0x25;
    }
    return result;
}
