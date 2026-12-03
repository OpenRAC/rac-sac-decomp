extern void HUD_SetUseEncodedTextColorTo__Fb(int enabled);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_FontSetColor__FUi(unsigned int color);

void HUD_SetRenderDefaults__Fv(void)
{
    HUD_SetUseEncodedTextColorTo__Fb(1);
    HUD_ResetHudRenderStates__Fv();
    HUD_SetGuWidgetRenderState__Fv();
    HUD_SetColorTargetColor__FUi(0x8000FF80U);
    HUD_FontSetColor__FUi(0xFFFFFFFFU);
}
