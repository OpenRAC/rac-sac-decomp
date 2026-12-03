/* Run the existing handlers in their original order. */

extern void HUD_SetUseEncodedTextColorTo__Fb(int);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUDDIAG_Render__Fv(void);

void HUD_RenderTopMost__Fv(void)
{
    HUD_SetGuWidgetRenderState__Fv();
    HUD_SetUseEncodedTextColorTo__Fb(1);
    HUDDIAG_Render__Fv();
}
