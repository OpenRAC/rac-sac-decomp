/* func_00169FE0 -- 100 bytes.
 *
 * A function of the boot executable at 0x00169FE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the position in the file with the callback of the object or, without
 * one, with the shared callback. Returns the result of the callback, or 0
 * when there is none.
 */

typedef int (*OpenFunc)(const char *name, int isWide, unsigned int *size, void **handle, void **userData);
typedef int (*CloseFunc)(void *handle, void *userData);
typedef int (*ReadFunc)(void *handle, void *buffer, unsigned int size, unsigned int *bytesRead, void *userData);
typedef int (*SeekFunc)(void *handle, unsigned int position, void *userData);

typedef struct Object {
    char pad_000[0x184];
    int flags;                  /* 0x184 */
    char pad_188[0x14];
    OpenFunc open;              /* 0x19C */
    CloseFunc close;            /* 0x1A0 */
    ReadFunc read;              /* 0x1A4 */
    SeekFunc seek;              /* 0x1A8 */
    void *handle;               /* 0x1AC */
    void *userData;             /* 0x1B0 */
} Object;

extern SeekFunc D_001B805C;

int func_00169FE0(Object *self, unsigned int position)
{
    if (self->seek) {
        int result = self->seek(self->handle, position, self->userData);
        if (result) return result;
    } else if (D_001B805C) {
        int result = D_001B805C(self->handle, position, self->userData);
        if (result) return result;
    }
    return 0;
}
