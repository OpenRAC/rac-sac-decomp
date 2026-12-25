/* HUDDIAG_ShowFor__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets how long the dialog stays up, two frames at the least.
 */

extern unsigned int D_FE_000FB718;

void HUDDIAG_ShowFor__FUi(unsigned int frames)
{
    D_FE_000FB718 = frames >= 2 ? frames : 2;
}
