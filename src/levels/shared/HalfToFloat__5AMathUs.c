/* HalfToFloat__5AMathUs -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a 16-bit half float to a float from the bit pattern that the integer
 * routine returns.
 */

typedef union FloatBits {
    float f;
    unsigned int u;
} FloatBits;

extern unsigned int HalfToFloatI__FUs(unsigned short half);

float HalfToFloat__5AMathUs(unsigned short half)
{
    FloatBits bits;

    bits.u = HalfToFloatI__FUs(half);
    return bits.f;
}
