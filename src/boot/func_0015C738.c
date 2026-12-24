/* func_0015C738 -- 48 bytes.
 *
 * A function of the boot executable at 0x0015C738; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the last two results to 0 when they are not null. Returns 37 if the
 * second or the third argument is null, otherwise 0.
 */

int func_0015C738(void *self, void *first, void *second, int *third, int *fourth)
{
    if (!second || !first) return 37;
    if (third) *third = 0;
    if (fourth) *fourth = 0;
    return 0;
}
