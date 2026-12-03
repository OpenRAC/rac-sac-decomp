/* Apply the renderer flags used for widgets. */

extern unsigned int D_L02_202EFC;
extern unsigned int D_L02_202F00;

struct DrawObjManager {
    unsigned char prefix[0x374E8];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L02_1FBA84;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L02_202F00 |= 1;
    D_L02_202EFC |= 1;
    D_L02_1FBA84->widgetFlag = 1;
    if (!(D_L02_202EFC & 4) || (D_L02_202F00 & 4)) {
        D_L02_202EFC |= 4;
        D_L02_202F00 &= ~4U;
    }
}
