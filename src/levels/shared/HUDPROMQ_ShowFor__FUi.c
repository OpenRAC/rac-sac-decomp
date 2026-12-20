/* HUDPROMQ_ShowFor__FUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the prompt queue is active, sets the prompt display time, with a minimum of 2.
 */

extern int D_FE_000FC820;
extern unsigned int D_FE_000FC82C;

void HUDPROMQ_ShowFor__FUi(unsigned int frames)
{
    if (D_FE_000FC820) {
        D_FE_000FC82C = frames < 2 ? 2 : frames;
    }
}
