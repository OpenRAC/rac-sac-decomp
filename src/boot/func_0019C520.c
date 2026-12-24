/* func_0019C520 -- 36 bytes.
 *
 * A function of the boot executable at 0x0019C520; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears the two lists of reboot handlers: the pointer and the count of the
 * first one and the 512-byte table of the second one.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifInitRebootNotify.c.
 */

typedef unsigned int size_t;

extern int D_001D1180;
extern int D_001D1184;
extern unsigned char D_002958C8[512];
extern void *func_001848AC(void *destination, int value, size_t size);

void func_0019C520(void)
{
    D_001D1180 = 0;
    D_001D1184 = 0;
    func_001848AC(D_002958C8, 0, sizeof(D_002958C8));
}
