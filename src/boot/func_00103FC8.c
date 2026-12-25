/* func_00103FC8 -- 36 bytes.
 *
 * A function of the boot executable at 0x00103FC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether a level has been seen: bit 0 of its byte in the table at 0x11A0
 * of the global state. The retail code also tests the address of the global state
 * against zero.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/MCP_HasLevelBeenSeen__FUi.c.
 */

extern unsigned char D_00206320[];

int func_00103FC8(unsigned int level)
{
    if (D_00206320)
        return (D_00206320 + 0x11A0)[level] & 1;
    return 0;
}
