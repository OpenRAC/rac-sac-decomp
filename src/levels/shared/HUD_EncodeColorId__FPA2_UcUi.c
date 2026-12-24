/* HUD_EncodeColorId__FPA2_UcUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the three-byte text escape that selects a colour: 0x90, the colour
 * number plus one, and a terminator. Numbers above 15 select colour 0; the
 * range is checked here and again by the byte conversion.
 */

static __inline__ unsigned char ColorCode(unsigned char id)
{
    if (id >= 16)
        id = 0;
    return id + 1;
}

void HUD_EncodeColorId__FPA2_UcUi(unsigned char (*out)[2], unsigned int id)
{
    if (id >= 16)
        id = 0;
    out[0][0] = 0x90;
    out[0][1] = ColorCode(id);
    out[1][0] = 0;
}
