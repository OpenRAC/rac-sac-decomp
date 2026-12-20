/* BeginRender__3Agl -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins a render frame: advances the stored render offset by the
 * instance's value, flags the render as active, then starts the render
 * manager and primitive manager.
 */

extern char _26AglSubMeshRenderParamsBase$s_globals[];
extern unsigned char D_FE_00225390;

extern char *Inst__3Ape(void);
extern void _BeginRender__3Agl(void);
extern void agxSetCullMode__F11AgxCullMode(int mode);
extern void BeginRender__12AglRenderMgr(void);
extern void BeginRender__10AglPrimMgr(void);

void BeginRender__3Agl(void)
{
    char *g = _26AglSubMeshRenderParamsBase$s_globals;
    float offset = *(float *)(g + 0x100);
    char *inst = Inst__3Ape();

    offset = offset + *(float *)(inst + 4);
    D_FE_00225390 = 1;
    *(float *)(g + 0x100) = offset;
    _BeginRender__3Agl();
    agxSetCullMode__F11AgxCullMode(0);
    BeginRender__12AglRenderMgr();
    BeginRender__10AglPrimMgr();
}
