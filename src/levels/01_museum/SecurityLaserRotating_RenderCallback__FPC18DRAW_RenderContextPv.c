/* Run the existing handlers in their original order. */

extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(unsigned long long, void *, void *);

void SecurityLaserRotating_RenderCallback__FPC18DRAW_RenderContextPv(unsigned long long argument1, int argument2)
{
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1,(float *)(argument2 + 0xc4),*(unsigned int **)(argument2 + 0xf8));
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1,(float *)(argument2 + 0xd0),*(unsigned int **)(argument2 + 0xf8));
}
