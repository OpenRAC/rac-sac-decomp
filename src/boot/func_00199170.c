/* func_00199170 -- 240 bytes.
 *
 * A function of the boot executable at 0x00199170; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 3 with a path and one word to the heap service of the I/O
 * processor, probably to load a file to that address. Copies at most 251
 * characters of the path. Returns the answer of the service, 0 when the service
 * is not connected or -1 when the call fails.
 * For a path that is too long the last byte of the buffer is set to 0 twice,
 * as in the retail code.
 */

typedef struct {
    void *address;
    char path[0xFC];
} HeapLoadRequest;

extern int D_001D01BC;
extern unsigned char D_00293040[];
extern HeapLoadRequest D_00293100;
extern int D_00293080;
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

int func_00199170(const char *path, void *address)
{
    int length;

    if (D_001D01BC < 0)
        return 0;
    for (length = 0; length < 0xFC; length++) {
        if ((D_00293100.path[length] = path[length]) == 0)
            break;
    }
    if (length == 0xFC) {
        D_00293100.path[0xFB] = 0;
        length = 0xFB;
    }
    D_00293100.address = address;
    D_00293100.path[0xFB] = 0;
    if (func_00194BF8(D_00293040, 3, 0, &D_00293100, length + 5,
                      &D_00293080, 4, 0, 0) < 0)
        return -1;
    return D_00293080;
}
