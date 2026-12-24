/* func_001443E8 -- 76 bytes.
 *
 * A function of the boot executable at 0x001443E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the first count floats of the table at offset 0xF8 of the object.
 * Returns 76 for more than 16 of them, 37 without a place for the result,
 * otherwise 0.
 */

int func_001443E8(char *self, float *levels, int count)
{
    float *from;
    int i;
    if (count > 16) return 76;
    if (!levels) return 37;
    from = (float *)(self + 0xF8);
    for (i = 0; i < count; i++) levels[i] = from[i];
    return 0;
}
