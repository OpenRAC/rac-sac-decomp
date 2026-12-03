/* Apply the renderer flags used for widgets. */

extern unsigned int D_L03_285BFC;
extern unsigned int D_L03_285C00;

struct DrawObjManager {
    unsigned char prefix[0x3B58C];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L03_27E784;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L03_285C00 |= 1;
    D_L03_285BFC |= 1;
    D_L03_27E784->widgetFlag = 1;
    if (!(D_L03_285BFC & 4) || (D_L03_285C00 & 4)) {
        D_L03_285BFC |= 4;
        D_L03_285C00 &= ~4U;
    }
}
