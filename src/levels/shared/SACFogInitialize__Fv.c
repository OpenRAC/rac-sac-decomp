/* SACFogInitialize__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the fog callback to run after the primitives are rendered.
 */

extern const char D_L01_002924F0[]; /* "PostPrim" */

extern void SACFogRenderCB__FPv(void *arg);
extern void SetPostRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType(const char *list, void (*callback)(void *), void *arg, int target);

void SACFogInitialize__Fv(void)
{
    SetPostRenderCB__16AglRenderListMgrPCcPFPv_vPv20AglRenderTargetEType(D_L01_002924F0, SACFogRenderCB__FPv, 0, 0);
}
