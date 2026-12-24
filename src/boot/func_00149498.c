/* func_00149498 -- 44 bytes.
 *
 * A function of the boot executable at 0x00149498; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears the 48 words that begin at the start of the object, the last one
 * first.
 */

void func_00149498(void *self)
{
    int *item = (int *)((char *)self + 0xBC);
    int i;
    for (i = 47; i >= 0; i--) *item-- = 0;
}
