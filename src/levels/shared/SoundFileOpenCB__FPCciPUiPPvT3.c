/* SoundFileOpenCB__FPCciPUiPPvT3 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the sound file by name, asks its virtual open operation for the
 * size, and returns the file handle; returns 0x17 when the open fails.
 */

extern char D_FE_00117380[];

struct FileVtable {
    unsigned char prefix[0x30];
    short adjustment;                 /* 0x30 */
    int (*open)(void *file);          /* 0x34 */
};

struct ApeFile {
    unsigned char prefix[0x110];
    const struct FileVtable *vtable;  /* 0x110 */
};

extern struct ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);

int SoundFileOpenCB__FPCciPUiPPvT3(const char *name, int unused, unsigned int *size,
                                   void **handle, void **unused2)
{
    struct ApeFile *file;
    int result = 0;

    file = Open__7ApeFilePCcT1(name, D_FE_00117380);
    if (file != 0) {
        const struct FileVtable *vtable = file->vtable;

        *size = vtable->open((unsigned char *)file + vtable->adjustment);
        *handle = file;
    } else {
        result = 0x17;
    }
    return result;
}
