/* func_001157B0 -- 56 bytes.
 *
 * A function of the boot executable at 0x001157B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Splits the float into four words (type, sign, exponent, mantissa) with
 * __unpack_f, inverts the stored sign, then passes the structure to
 * func_00114C78.
 */

extern void __unpack_f(void *source, void *parts);
extern void func_00114C78(void *parts);

struct Parts
{
    int type;
    int sign;
    int exponent;
    int mantissa;
};

void func_001157B0(float value)
{
    float bits = value;
    struct Parts parts;

    __unpack_f(&bits, &parts);
    parts.sign = !parts.sign;
    func_00114C78(&parts);
}
