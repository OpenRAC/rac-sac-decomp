/* func_00197898 -- 200 bytes.
 *
 * A function of the boot executable at 0x00197898; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a directory through the file service of the I/O processor. Starts the
 * service when needed, reserves a descriptor, sends the path and stores the
 * descriptor of the service. Returns the index of the descriptor, -19 when
 * none is free, or the error of the service, in which case the descriptor is
 * free again.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDopen.c.
 */

struct SifFileSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

extern struct SifFileSlot D_00292D40[];
extern int D_001D01A4;
extern int D_001D01B0;
extern int func_00195A10(int mode);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern struct SifFileSlot *func_00195418(void);
extern int func_00197120(const char *path, int command);
extern int func_00190DA0(int sema);
extern int func_00190D80(int sema);

int func_00197898(const char *path)
{
    struct SifFileSlot *slot;
    int fd;

    func_00195A10(9);
    if (D_001D01A4 == 0)
        func_00195B38();
    func_00195A40();

    slot = func_00195418();
    if (slot == 0)
        return -19;

    fd = func_00197120(path, 9);
    if (fd < 0) {
        func_00190DA0(D_001D01B0);
        slot->flags = 0;
        func_00190D80(D_001D01B0);
        return fd;
    }

    func_00190DA0(D_001D01B0);
    slot->fd = fd;
    fd = slot - D_00292D40;
    func_00190D80(D_001D01B0);
    return fd;
}
