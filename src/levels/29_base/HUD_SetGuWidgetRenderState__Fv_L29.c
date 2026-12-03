/* Apply the renderer flags used for widgets. */

extern unsigned int D_L29_26EF7C;
extern unsigned int D_L29_26EF80;

struct DrawObjManager {
    unsigned char prefix[0x4D6A8];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_L29_267B04;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_L29_26EF80 |= 1;
    D_L29_26EF7C |= 1;
    D_L29_267B04->widgetFlag = 1;
    if (!(D_L29_26EF7C & 4) || (D_L29_26EF80 & 4)) {
        D_L29_26EF7C |= 4;
        D_L29_26EF80 &= ~4U;
    }
}
