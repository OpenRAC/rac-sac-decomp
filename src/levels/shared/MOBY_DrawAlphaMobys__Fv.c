/* Run the existing handlers in their original order. */

extern void MOBY_DrawCallbackMobys__F15MobyRenderStage(unsigned int);

void MOBY_DrawAlphaMobys__Fv(void)
{
    MOBY_DrawCallbackMobys__F15MobyRenderStage(2);
    MOBY_DrawCallbackMobys__F15MobyRenderStage(3);
}
