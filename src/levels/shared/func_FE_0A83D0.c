/* func_FE_0A83D0 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the IOP up at start: with the reboot flag set it is restarted on the
 * disc's own image first; then the serial port and pad modules are loaded.
 */

#define APE_FLAG_REBOOT_IOP 0x100000000ULL

extern unsigned long long D_FE_00226958;

extern void sceSifInitRpc(int mode);
extern int sceSifRebootIop(const char *image);
extern int sceSifSyncIop(void);
extern int sceSifInitIopHeap(void);
extern int sceSifLoadFileReset(void);
extern int sceCdInit(int mode);
extern int sceCdDiskReady(int mode);
extern int sceFsReset(void);
extern void func_FE_0A8358(void);
extern int apePs2LoadIrx__FPCciT0(const char *name, int argc, const char *argv);

int func_FE_0A83D0(void)
{
    const char *image;
    int done;

    if (D_FE_00226958 & APE_FLAG_REBOOT_IOP) {
        sceSifInitRpc(0);
        sceCdInit(0);
        func_FE_0A8358();
        sceFsReset();
        sceCdDiskReady(0);

        image = "cdrom0:\\IOPRP310.IMG;1";
        do {
            done = sceSifRebootIop(image);
        } while (!done);
        do {
            done = sceSifSyncIop();
        } while (!done);

        sceSifInitRpc(0);
        sceCdInit(0);
        func_FE_0A8358();
        sceFsReset();
        sceCdDiskReady(0);
        sceSifInitIopHeap();
    } else {
        sceSifInitRpc(0);
        sceSifInitIopHeap();
        sceSifLoadFileReset();
        sceFsReset();
    }

    apePs2LoadIrx__FPCciT0("sio2man.irx", 0, 0);
    apePs2LoadIrx__FPCciT0("padman.irx", 0, 0);
    return 1;
}
