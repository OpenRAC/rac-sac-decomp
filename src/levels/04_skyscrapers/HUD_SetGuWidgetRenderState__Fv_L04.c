/* Apply the renderer flags used for widgets. */

extern unsigned int D_L04_27A1FC;
extern unsigned int D_L04_27A200;

struct DrawObjManager {
    unsigned char prefix[0x243B8];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L04_272D84;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L04_27A200 |= 1;
    D_L04_27A1FC |= 1;
    D_L04_272D84->widgetFlag = 1;
    if (!(D_L04_27A1FC & 4) || (D_L04_27A200 & 4)) {
        D_L04_27A1FC |= 4;
        D_L04_27A200 &= ~4U;
    }
}
