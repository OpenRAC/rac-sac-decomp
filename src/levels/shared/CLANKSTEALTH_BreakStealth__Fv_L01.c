/* CLANKSTEALTH_BreakStealth__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the running stealth streak: the experience multiplier returns to one and
 * the streak is marked as broken.
 */

extern unsigned char D_L01_0026B5E9; /* stealth experience can be gained */
extern unsigned char D_L01_0026B5E8; /* stealth was broken */
extern float D_L01_0026B5E4;         /* experience multiplier */

void CLANKSTEALTH_BreakStealth__Fv(void)
{
    if (D_L01_0026B5E9) {
        D_L01_0026B5E4 = 1.0f;
        D_L01_0026B5E8 = 1;
    }
}
