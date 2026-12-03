/* Forward the operation to the existing handler. */

extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(unsigned long long, unsigned long long, unsigned long long);

void Lvl01TimingLaser_RenderCallback__FPC18DRAW_RenderContextPv(unsigned long long argument1, int argument2)
{
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig (argument1, (long)(argument2 + 0xcc), (long)*(int *)(argument2 + 0xf4));
}
