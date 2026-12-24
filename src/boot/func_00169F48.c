/* func_00169F48 -- 80 bytes.
 *
 * A function of the boot executable at 0x00169F48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the file with the callback of the object or, without one, with the
 * shared callback. Returns 0.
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

extern CloseFunc D_001B8054;

int func_00169F48(Object *self)
{
    if (self->close) {
        self->close(self->handle, self->userData);
    } else if (D_001B8054) {
        D_001B8054(self->handle, self->userData);
    }
    return 0;
}
