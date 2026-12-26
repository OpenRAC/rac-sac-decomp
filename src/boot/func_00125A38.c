/* func_00125A38 -- 348 bytes.
 *
 * A function of the boot executable at 0x00125A38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Drops one reference to the link with the I/O processor. The last one waits
 * until the link is ready, cancels all file requests, unregisters every
 * sound callback of both channels, stops and unloads the module, removes the
 * command handler and frees the buffers. Returns 1 when the link was closed
 * and 0 otherwise. The result word of the stopped module and the results of
 * the calls are not used.
 *
 * The ready word and the links are volatile because the reply handler of the
 * link changes them at interrupt time.
 */

struct RadSoundCallback {
    int fields00[3];
    volatile int state;
    unsigned int channel;
    int (*callback)(struct RadSoundCallback *);
    struct RadSoundCallback * volatile prev;
    struct RadSoundCallback * volatile next;
};

extern int D_001B7900;
extern unsigned char *D_001B7960[2];
extern int D_00288B90;
extern int D_00288BA0;
extern volatile int D_00288BAC;
extern struct RadSoundCallback D_00288C48[2];
extern struct RadSoundCallback D_00288C88[2];
extern unsigned char *D_00288D08[16];
extern void func_00121F68(void *p);
extern int func_00125E48(void);
extern int func_00126808(struct RadSoundCallback *callback);
extern void func_00193E70(int i);
extern int func_00199880(int, int, int, int *);
extern int sceSifUnloadModule(int id);

int func_00125A38(void)
{
    int result;

    if (D_001B7900 && --D_001B7900 == 0) {
        for (;;) {
            if (D_00288BAC != 0)
                break;
        }
        func_00125E48();
        while (D_00288C48[0].next != &D_00288C88[0])
            func_00126808(D_00288C48[0].next);
        while (D_00288C48[1].next != &D_00288C88[1])
            func_00126808(D_00288C48[1].next);
        func_00199880(D_00288B90, 0, 0, &result);
        sceSifUnloadModule(D_00288B90);
        func_00193E70(D_00288BA0);
        if (D_00288D08[0]) {
            func_00121F68(D_00288D08[0]);
            D_001B7960[0] = 0;
            D_001B7960[1] = 0;
        }
        return 1;
    }
    return 0;
}
