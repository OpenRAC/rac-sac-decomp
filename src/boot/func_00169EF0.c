/* func_00169EF0 -- 88 bytes.
 *
 * A function of the boot executable at 0x00169EF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a file with the callback of the object or, without one, with the
 * shared callback. The callback receives bit 2 of the flags and fills in the
 * size, the handle and the user data. Returns its result, or 0 when there is
 * no callback.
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

extern OpenFunc D_001B8050;

int func_00169EF0(Object *self, const char *name, unsigned int *size)
{
    int result = 0;

    if (self->open) {
        result = self->open(name, (self->flags >> 2) & 1, size, &self->handle, &self->userData);
    } else if (D_001B8050) {
        result = D_001B8050(name, (self->flags >> 2) & 1, size, &self->handle, &self->userData);
    }
    return result;
}
