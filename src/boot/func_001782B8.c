/* func_001782B8 -- 32 bytes.
 *
 * A function of the boot executable at 0x001782B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the error mask register of the first vector interface from three flags:
 * the interrupt bit, the DMA tag mismatch and the unknown command. Returns the
 * value written.
 */

#define VIF0_ERR (*(volatile unsigned int *)0x10003820)

int func_001782B8(int interrupt, int tagMismatch, int badCommand)
{
    unsigned int mask = interrupt | (tagMismatch << 1) | (badCommand << 2);

    VIF0_ERR = mask;
    return mask;
}
