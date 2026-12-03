/* Apply the renderer flags used for widgets. */

extern unsigned int D_L17_1EB37C;
extern unsigned int D_L17_1EB380;

struct DrawObjManager {
    unsigned char prefix[0x32428];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L17_1E3F04;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L17_1EB380 |= 1;
    D_L17_1EB37C |= 1;
    D_L17_1E3F04->widgetFlag = 1;
    if (!(D_L17_1EB37C & 4) || (D_L17_1EB380 & 4)) {
        D_L17_1EB37C |= 4;
        D_L17_1EB380 &= ~4U;
    }
}
