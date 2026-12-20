/* Initialize__19AglStencilShadowMgr -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the shared stencil shadow manager and marks it initialized.
 */

extern unsigned char _19AglStencilShadowMgr$s_initialized;

extern void Initialize__23AglStencilShadowMgrBase(void);

void Initialize__19AglStencilShadowMgr(void)
{
    Initialize__23AglStencilShadowMgrBase();
    _19AglStencilShadowMgr$s_initialized = 1;
}
