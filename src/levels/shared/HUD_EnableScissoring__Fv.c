/* Enable scissoring in both render state words. */

extern unsigned int D_FE_0FB44C;
extern unsigned int D_FE_0FB450;

void HUD_EnableScissoring__Fv(void)
{
    D_FE_0FB450 |= 8;
    D_FE_0FB44C |= 8;
}
