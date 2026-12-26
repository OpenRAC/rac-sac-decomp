/* func_00100A58 -- 252 bytes.
 *
 * A function of the boot executable at 0x00100A58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the I/O processor: initializes the remote calls, the disc drive and
 * the file service, reboots the processor with the image D_001FAC30, waits until
 * it runs again, repeats the initialization and loads the six modules for
 * controllers, memory cards and sound. Returns 1.
 */

extern const char D_001FAC30[];
extern const char D_001FAC48[];
extern const char D_001FAC60[];
extern const char D_001FAC78[];
extern const char D_001FAC90[];
extern const char D_001FACA8[];
extern const char D_001FACC0[];

extern void func_00194270(unsigned int mode);
extern int func_00183A50(int mode);
extern void func_00100C80(void);
extern int func_00195DD0(void);
extern int sceCdDiskReady(int mode);
extern int sceSifRebootIop(const char *image);
extern int sceSifSyncIop(void);
extern int sceSifInitIopHeap(void);
extern void func_00100B70(const char *path);

int func_00100A58(void)
{
    const char *image;

    func_00194270(0);
    func_00183A50(0);
    func_00100C80();
    func_00195DD0();
    sceCdDiskReady(0);
    image = D_001FAC30;
    do {
    } while (sceSifRebootIop(image) == 0);
    do {
    } while (sceSifSyncIop() == 0);
    func_00194270(0);
    func_00183A50(0);
    func_00100C80();
    func_00195DD0();
    sceCdDiskReady(0);
    sceSifInitIopHeap();
    func_00100B70(D_001FAC48);
    func_00100B70(D_001FAC60);
    func_00100B70(D_001FAC78);
    func_00100B70(D_001FAC90);
    func_00100B70(D_001FACA8);
    func_00100B70(D_001FACC0);
    return 1;
}
