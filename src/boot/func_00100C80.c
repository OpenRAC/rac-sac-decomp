/* func_00100C80 -- 136 bytes.
 *
 * A function of the boot executable at 0x00100C80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks the disc drive once for the kind of disc, CD or DVD, and prints a message
 * when it is neither, in which case a DVD is assumed. Then sets the drive to that
 * kind.
 */

extern int D_0019EF5C;
extern const char D_001FAF18[];
extern int func_001843E8(void);
extern int func_001844A8(int media);
extern int func_00186368(const char *format, ...);

void func_00100C80(void)
{
    int type;

    if (D_0019EF5C == -1) {
        type = func_001843E8();
        switch (type) {
        case 0x12:
            D_0019EF5C = 1;
            break;
        case 0x14:
            D_0019EF5C = 2;
            break;
        default:
            func_00186368(D_001FAF18, type);
            D_0019EF5C = 2;
            break;
        }
    }
    func_001844A8(D_0019EF5C);
}
