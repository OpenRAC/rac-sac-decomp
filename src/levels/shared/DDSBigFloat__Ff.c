/* DDSBigFloat__Ff -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of a float.
 */

typedef union FloatBits {
    float f;
    unsigned int u;
    unsigned char b[4];
} FloatBits;

float DDSBigFloat__Ff(float value)
{
    FloatBits in, out;

    in.f = value;
    out.b[0] = in.b[3];
    out.b[1] = in.b[2];
    out.b[2] = in.b[1];
    out.b[3] = in.b[0];
    return out.f;
}
