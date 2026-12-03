/* Apply the renderer flags used for widgets. */

extern unsigned int D_L30_24E07C;
extern unsigned int D_L30_24E080;

struct DrawObjManager {
    unsigned char prefix[0x55028];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L30_246C04;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L30_24E080 |= 1;
    D_L30_24E07C |= 1;
    D_L30_246C04->widgetFlag = 1;
    if (!(D_L30_24E07C & 4) || (D_L30_24E080 & 4)) {
        D_L30_24E07C |= 4;
        D_L30_24E080 &= ~4U;
    }
}
