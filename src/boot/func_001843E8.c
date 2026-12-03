/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/sceCdGetDiskType.c
 */

/* libcdvd func_001843E8, retail 0x01EC3678 (40 bytes):
 *   r = func_00184350(); return ~r ? r : 0;   (i.e. -1 -> 0)
 */
extern int func_00184350(void);

int func_001843E8(void) {
    int r = func_00184350();
    return ~r ? r : 0;
}
