/* CLANKSTEALTH_TextIdForMultipler__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Returns the text that announces the current stealth multiplier; the texts
 * follow each other, one per step of 0.03.
 */

extern float D_L01_0026B5E4; /* experience multiplier */

int CLANKSTEALTH_TextIdForMultipler__Fv(void)
{
    return (int)((D_L01_0026B5E4 - 1.0f) / 0.03f) + 0xA6A;
}
