/* func_001157E8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001157E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores four words (type, sign, exponent, mantissa) in a structure and passes
 * it to func_00114C78, whose float result is returned.
 */

extern float func_00114C78(void *parts);

struct Parts
{
    int type;
    int sign;
    int exponent;
    int mantissa;
};

float func_001157E8(int type, int sign, int exponent, int mantissa)
{
    struct Parts parts;

    parts.type = type;
    parts.sign = sign;
    parts.exponent = exponent;
    parts.mantissa = mantissa;
    return func_00114C78(&parts);
}
