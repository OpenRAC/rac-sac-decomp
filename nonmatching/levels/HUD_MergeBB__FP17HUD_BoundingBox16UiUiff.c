/* HUD_MergeBB__FP17HUD_BoundingBox16UiUiff -- 112 bytes. FE.REL 0x034AC8 (31 placements).
 *
 * Not a match. Profile rac5-gnu-ee-trial:-O2 -G0.
 * First difference: body byte 0x18; 6 of 28 words differ.
 * Under the alternate trial profile the prologue matches up to the point
 * where the copy of the second id into a saved register is scheduled before
 * the float move and the register saves. Retail does the float move and the
 * two saves first and the id copy last. The same swap appears before the
 * second box fetch: retail sets up the float argument before the id
 * argument, and the compiled code does the reverse. Mismatch class is
 * instruction scheduling of the argument setup.
 *
 * Fetches the bounding boxes of two HUD elements, each from an id and a
 * float scale, into two local boxes, and merges them into the destination
 * box.
 *
 * Reopen under the trial profile with the second scale copied into a local
 * float before the first fetch, which changes when the float move is
 * scheduled in both call setups. If the order still does not change, the
 * profile question stays open.
 */
typedef struct HUD_Box {
    short x_00;
    char pad_02[6];
    unsigned short w_08;
    char pad_0A[2];
    unsigned short h_0C;
    char pad_0E[2];
} HUD_Box;

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_Box *box, float scale);
extern void HUD_MergeBB__FP17HUD_BoundingBox16N20(HUD_Box *dst, HUD_Box *a, HUD_Box *b);

void HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_Box *dst, unsigned int id_a, unsigned int id_b, float scale_a, float scale_b)
{
    HUD_Box box_a;
    HUD_Box box_b;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(id_a, &box_a, scale_a);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(id_b, &box_b, scale_b);
    HUD_MergeBB__FP17HUD_BoundingBox16N20(dst, &box_a, &box_b);
}
