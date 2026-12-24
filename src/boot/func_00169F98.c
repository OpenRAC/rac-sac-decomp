/* func_00169F98 -- 68 bytes.
 *
 * A function of the boot executable at 0x00169F98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads from the file with the callback of the object or, without one, with
 * the shared callback. Returns the result of the callback, or 0 when there
 * is none.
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

extern ReadFunc D_001B8058;

int func_00169F98(Object *self, void *buffer, unsigned int size, unsigned int *bytesRead)
{
    int result = 0;

    if (self->read) {
        result = self->read(self->handle, buffer, size, bytesRead, self->userData);
    } else if (D_001B8058) {
        result = D_001B8058(self->handle, buffer, size, bytesRead, self->userData);
    }
    return result;
}
