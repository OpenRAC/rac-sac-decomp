/* Apply the render-state flags for drawing widgets. */

struct DrawObjManager {
    unsigned char prefix[0x2C3B8];
    unsigned char widgetFlag;
};

extern struct DrawObjManager *D_FE_0F4F7C;
extern unsigned int D_FE_0FB44C;
extern unsigned int D_FE_0FB450;

void HUD_SetGuWidgetRenderState__Fv(void)
{
    D_FE_0FB450 |= 1;
    D_FE_0FB44C |= 1;
    D_FE_0F4F7C->widgetFlag = 1;
    if (!(D_FE_0FB44C & 4) || (D_FE_0FB450 & 4)) {
        D_FE_0FB44C |= 4;
        D_FE_0FB450 &= ~4U;
    }
}
