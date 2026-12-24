/* func_00152570 -- 40 bytes.
 *
 * A function of the boot executable at 0x00152570; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the object through the result pointer. Returns 0, 36 when the
 * object is null, or 37 when the result pointer is null.
 */

int func_00152570(void *object, void **result)
{
    if (result == 0) {
        return 37;
    }
    if (object == 0) {
        return 36;
    }
    *result = object;
    return 0;
}
