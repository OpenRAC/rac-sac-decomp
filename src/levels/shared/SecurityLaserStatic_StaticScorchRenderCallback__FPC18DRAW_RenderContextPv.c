/* Forward the operation to the existing handler. */

extern void SecurityLaserBeam_DrawScorchStatic__FP17SecurityLaserBeamPC4VEC3(int, void *);

void SecurityLaserStatic_StaticScorchRenderCallback__FPC18DRAW_RenderContextPv(unsigned long long argument1, int argument2)
{
    SecurityLaserBeam_DrawScorchStatic__FP17SecurityLaserBeamPC4VEC3 (argument2 + 0xc, (float *)(argument2 + 0x124));
}
