/* Enable the dithering bit in the renderer state. */

extern unsigned int D_FE_0FB44C;
extern unsigned int D_FE_0FB450;

void HUD_EnableDithering__Fv(void)
{
    if (!(D_FE_0FB44C & 0x10U) || !(D_FE_0FB450 & 0x10U)) {
        D_FE_0FB44C |= 0x10U;
        D_FE_0FB450 |= 0x10U;
    }
}
