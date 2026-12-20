/* HUD_PrintHelpLineLeft__FPCUiUiPff -- 72 bytes. FE.REL 0x034EA0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x19; 2 of 18 words differ.
 * Only the placement of two moves around the first call differs. Retail
 * sets up the address of the local box before the call and copies the float
 * pointer into its saved register in the delay slot; the compiled code does
 * the pointer copy before the call and uses the delay slot for the box
 * address. Mismatch class is instruction scheduling of the delay slot.
 *
 * Computes the bounding box for a left-aligned help line from an id and a
 * float scale, then prints the line with the box and an output float
 * pointer.
 *
 * Reopen with a form that makes the saved copy of the pointer argument live
 * only after the first call is set up, for example passing the pointer
 * through a differently typed parameter or computing the second call's
 * arguments in a different statement order; struct and float-array
 * stand-ins for the box have already shown no effect, so the next variation
 * should be in the argument expressions.
 */
struct HUD_BoundingBox16 {
    char data[16];
};

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int v, struct HUD_BoundingBox16 *bb, float f);
extern void HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *p, struct HUD_BoundingBox16 *bb, float *out);

void HUD_PrintHelpLineLeft__FPCUiUiPff(const unsigned int *p, unsigned int v, float *out, float f)
{
    struct HUD_BoundingBox16 bb;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(v, &bb, f);
    HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(p, &bb, out);
}
