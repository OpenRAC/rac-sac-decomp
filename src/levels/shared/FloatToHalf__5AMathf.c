/* FloatToHalf__5AMathf -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a float to a 16-bit half float by passing its bit pattern to the
 * integer routine.
 */

typedef union FloatBits {
    float f;
    unsigned int u;
} FloatBits;

extern unsigned short FloatToHalfI__FUi(unsigned int bits);

unsigned short FloatToHalf__5AMathf(float value)
{
    FloatBits bits;

    bits.f = value;
    return FloatToHalfI__FUi(bits.u);
}
