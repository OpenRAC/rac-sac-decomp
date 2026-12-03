/* Apply the renderer flags used for widgets. */

extern unsigned int D_L05_1F43FC;
extern unsigned int D_L05_1F4400;

struct DrawObjManager {
    unsigned char prefix[0x4EC28];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L05_1ECF84;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L05_1F4400 |= 1;
    D_L05_1F43FC |= 1;
    D_L05_1ECF84->widgetFlag = 1;
    if (!(D_L05_1F43FC & 4) || (D_L05_1F4400 & 4)) {
        D_L05_1F43FC |= 4;
        D_L05_1F4400 &= ~4U;
    }
}
