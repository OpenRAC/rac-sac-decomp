/* Run the existing handlers in their original order. */

extern void MOBY_DrawCallbackMobys__F15MobyRenderStage(unsigned int);

void MOBY_DrawOpaqueMobys__Fv(void)
{
    MOBY_DrawCallbackMobys__F15MobyRenderStage(0);
    MOBY_DrawCallbackMobys__F15MobyRenderStage(1);
}
