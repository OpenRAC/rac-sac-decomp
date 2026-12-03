/* Forward the operation to the existing handler. */

extern void AnimTranslator_Stop__FP14AnimTranslator(int);

void End__14ClankSuperKick(int argument1)
{
    AnimTranslator_Stop__FP14AnimTranslator(*(int *)(*(int *)(argument1 + 4) + 0x10) + 0x1154);
}
