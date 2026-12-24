/* HUD_GetHangulJammoScaledCharWidth__FUcf -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the width in pixels of a Hangul jamo at the given scale, from the
 * last byte of its entry in the jamo table.
 */

extern unsigned char D_FE_000F6738[];

unsigned int HUD_GetHangulJammoScaledCharWidth__FUcf(unsigned char code, float scale)
{
    unsigned char *row = D_FE_000F6738 + ((code - 0x31) & 0xFF) * 4;

    return (unsigned int)(row[3] * scale);
}
