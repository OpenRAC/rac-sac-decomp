/* SetLocalToCamera__14AglPrimCmndBufRC4AMtxP6AMtx44 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the local matrix by the render target's camera matrix into the shared local-to-camera matrix.
 */

struct AMtx;
struct AMtx44;

extern char *_12AglRenderMgr$s_pRenderTarget;
extern char D_FE_002269C0[];

extern void Mul__4AMtxRC4AMtxT1(void *dst, const struct AMtx *a, const void *b);

void SetLocalToCamera__14AglPrimCmndBufRC4AMtxP6AMtx44(void *self, const struct AMtx *local,
                                                      struct AMtx44 *out)
{
    Mul__4AMtxRC4AMtxT1(D_FE_002269C0, local, _12AglRenderMgr$s_pRenderTarget + 0x140);
}
