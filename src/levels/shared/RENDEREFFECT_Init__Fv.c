extern unsigned char D_L01_255084;
extern void RENDEREFFECT_SetSuperBloom__Fb(int enabled);

void RENDEREFFECT_Init__Fv(void)
{
    D_L01_255084 = 0;
    RENDEREFFECT_SetSuperBloom__Fb(0);
}
