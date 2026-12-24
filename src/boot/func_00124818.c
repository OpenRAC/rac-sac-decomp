/* func_00124818 -- 108 bytes.
 *
 * A function of the boot executable at 0x00124818; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Frees the luma table block and the clamp table block of the video conversion
 * when they exist, and resets their keys to -1 so that the next setup builds
 * them again.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/FreeYUVGlobalMemory.c.
 */

extern void func_00121F68(void *);
extern void *D_001B67E0;
extern int D_001B7874;
extern void *D_001B67F4;
extern int D_001B7878;

void func_00124818(void)
{
    if (D_001B67E0 != 0) {
        func_00121F68(D_001B67E0);
        D_001B7874 = -1;
        D_001B67E0 = 0;
    }
    if (D_001B67F4 != 0) {
        func_00121F68(D_001B67F4);
        D_001B7878 = -1;
        D_001B67F4 = 0;
    }
}
