/* Run the existing handlers in their original order. */

extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(unsigned long long, unsigned long long, unsigned long long);

void GuardLaser_RenderCallback__FPC18DRAW_RenderContextPv(unsigned long long argument1, int argument2)
{
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1,(long)(argument2 + 0xc4),(long)*(int *)(argument2 + 0xf8));
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1,(long)(argument2 + 0xd0),(long)*(int *)(argument2 + 0xf8));
}
