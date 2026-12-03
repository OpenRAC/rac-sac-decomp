/* Run the existing handlers in their original order. */

extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(unsigned long long, void *, void *);
extern void SecurityLaserBeam_DrawScorchStatic__FP17SecurityLaserBeamPC4VEC3(int, void *);

void SecurityLaserStatic_BurstsAndStaticScorchRenderCallback__FPC18DRAW_RenderContextPv(unsigned long long argument1, int argument2)
{
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1,(float *)(argument2 + 0xcc),*(unsigned int **)(argument2 + 0x100));
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1,(float *)(argument2 + 0xd8),*(unsigned int **)(argument2 + 0x100));
    SecurityLaserBeam_DrawScorchStatic__FP17SecurityLaserBeamPC4VEC3 (argument2 + 0xc,(float *)(argument2 + 0x124));
}
