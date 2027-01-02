/* HUDBOSSBAR_Flash__FUif -- 80 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a flash of the boss bar in the given colour, lasting the given number
 * of seconds, unless the previous one is still running.
 */

extern float D_L01_0025CACC;
extern float D_L01_0025CAD0;
extern unsigned int D_L01_0025CAD4;

void HUDBOSSBAR_Flash__FUif(unsigned int color, float seconds)
{
    if (!(D_L01_0025CACC < 1.0f)) {
        D_L01_0025CAD4 = color;
        D_L01_0025CACC = 0.0f;
        D_L01_0025CAD0 = 1.0f / (seconds * 25.0f);
    }
}
