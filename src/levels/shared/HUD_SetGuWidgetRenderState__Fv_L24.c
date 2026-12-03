/* Apply the renderer flags used for widgets. */

extern unsigned int D_L24_21277C;
extern unsigned int D_L24_212780;

struct DrawObjManager {
    unsigned char prefix[0x48828];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L24_20B304;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L24_212780 |= 1;
    D_L24_21277C |= 1;
    D_L24_20B304->widgetFlag = 1;
    if (!(D_L24_21277C & 4) || (D_L24_212780 & 4)) {
        D_L24_21277C |= 4;
        D_L24_212780 &= ~4U;
    }
}
