/* Forward the operation to the existing handler. */

extern void StickyBomb_Explode__FP4Moby(unsigned long long);

void KillEffect__17StickyBombContentP4Moby(int argument1)
{
    StickyBomb_Explode__FP4Moby((long)*(int *)(argument1 + 0xc));
}
