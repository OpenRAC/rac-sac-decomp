/* Apply the renderer flags used for widgets. */

extern unsigned int D_L09_283EFC;
extern unsigned int D_L09_283F00;

struct DrawObjManager {
    unsigned char prefix[0x4358C];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L09_27CA84;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L09_283F00 |= 1;
    D_L09_283EFC |= 1;
    D_L09_27CA84->widgetFlag = 1;
    if (!(D_L09_283EFC & 4) || (D_L09_283F00 & 4)) {
        D_L09_283EFC |= 4;
        D_L09_283F00 &= ~4U;
    }
}
