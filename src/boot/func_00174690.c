/* func_00174690 -- 160 bytes.
 *
 * A function of the boot executable at 0x00174690; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the command link to the I/O processor when the flag is set, and
 * installs a command buffer of the given size, unless one was installed before,
 * which is then put back. A calling thread of priority 1 gets priority 32.
 * Returns 0.
 */

typedef struct ThreadStatus {
    int unk_00[6];
    int priority;       /* 0x18 */
    int unk_1C[5];
} ThreadStatus;

extern char D_0028ABE0[];
extern int func_00190BF0(int thread, int priority);
extern int func_00190C50(void);
extern int func_00190C60(int thread, ThreadStatus *status);
extern void func_00190FE0(int mode);
extern void func_00193B10(void);
extern void *sceSifSetCmdBuffer(void *buffer, int size);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_00174690(int size, int initialize)
{
    ThreadStatus status;
    void *previous;

    if (initialize) {
        func_00193B10();
    }
    func_00190FE0(0);
    func_0019A4F0();
    previous = sceSifSetCmdBuffer(D_0028ABE0, size);
    if (previous) {
        sceSifSetCmdBuffer(previous, size);
    }
    func_0019A540();
    func_00190C60(func_00190C50(), &status);
    if (status.priority == 1) {
        func_00190BF0(func_00190C50(), 32);
    }
    return 0;
}
