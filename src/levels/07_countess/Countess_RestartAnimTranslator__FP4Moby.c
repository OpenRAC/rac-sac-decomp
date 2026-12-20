/* Countess_RestartAnimTranslator__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the animation translator held in the moby's private state block
 * and starts it again from the beginning.
 */

struct Moby;

extern void AnimTranslator_Stop__FP14AnimTranslator(void *translator);
extern void AnimTranslator_Start__FP14AnimTranslatorb(void *translator, int restart);

void Countess_RestartAnimTranslator__FP4Moby(struct Moby *moby)
{
    unsigned char *translator;

    translator = *(unsigned char **)((unsigned char *)moby + 0x58);
    translator += 4;
    AnimTranslator_Stop__FP14AnimTranslator(translator);
    AnimTranslator_Start__FP14AnimTranslatorb(translator, 1);
}
