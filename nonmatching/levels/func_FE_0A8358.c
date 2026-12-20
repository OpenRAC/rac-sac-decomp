/* func_FE_0A8358 -- 120 bytes. FE.REL 0x0A8358 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x38; 3 of 30 words differ.
 * Branch layout. Retail tests for the second expected type with a branch
 * that goes straight to the shared mode-2 store, so the warning is the
 * fall-through of the default path. The compiled code inverts that test so
 * it branches to the warning instead, and it places a separate mode-2
 * assignment in the delay slot of the jump that handles the second type,
 * where retail has a nop.
 *
 * Sets the disc media mode on first use: it reads the disc type, maps one
 * type to mode 1 and the other expected type to mode 2, warns for any
 * unexpected type, stores the mode, then applies it through the CD mode
 * call.
 *
 * Reopen with the second expected type and the default arm sharing one
 * mode-2 assignment, for example an if chain where the mode defaults to 2
 * and only the unexpected case warns, rather than a switch with two
 * separate arms.
 */
struct ApeLog;
extern int D_FE_0010A510;
extern struct ApeLog D_FE_00131D40;
extern int sceCdGetDiskType(void);
extern int sceCdMmode(int mode);
extern void Warn__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void func_FE_0A8358(void)
{
    int disk;
    int mode;

    if (D_FE_0010A510 == -1) {
        disk = sceCdGetDiskType();
        switch (disk) {
        case 0x14:
            mode = 2;
            break;
        case 0x12:
            mode = 1;
            break;
        default:
            Warn__6ApeLogPCce(&D_FE_00131D40, (const char *)disk);
            mode = 2;
            break;
        }
        D_FE_0010A510 = mode;
    }
    sceCdMmode(D_FE_0010A510);
}
