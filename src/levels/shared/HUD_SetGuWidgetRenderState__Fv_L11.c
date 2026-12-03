/* Apply the renderer flags used for widgets. */

extern unsigned int D_L11_27517C;
extern unsigned int D_L11_275180;

struct DrawObjManager {
    unsigned char prefix[0x22428];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L11_26DD04;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L11_275180 |= 1;
    D_L11_27517C |= 1;
    D_L11_26DD04->widgetFlag = 1;
    if (!(D_L11_27517C & 4) || (D_L11_275180 & 4)) {
        D_L11_27517C |= 4;
        D_L11_275180 &= ~4U;
    }
}
