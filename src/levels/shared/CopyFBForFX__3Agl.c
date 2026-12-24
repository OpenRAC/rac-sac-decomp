/* CopyFBForFX__3Agl -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes the current frame as the one the effects copy of the frame buffer was
 * last asked for, and returns the texture that holds the copy.
 * Both ways out return the same texture, as in the retail code.
 */

extern int D_FE_00108AF0;
extern void *D_FE_00108AF4;
extern int D_FE_0022538C;

void *CopyFBForFX__3Agl(void)
{
    if (D_FE_00108AF0 == D_FE_0022538C)
        return D_FE_00108AF4;
    D_FE_00108AF0 = D_FE_0022538C;
    return D_FE_00108AF4;
}
