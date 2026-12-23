/* Initialize__3Agl -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the graphics library: the platform layer first, then the screen's
 * aspect ratio and every resource manager.
 */

typedef struct AglGlobals {
    char pad_00[0x10];
    float aspect;                           /* 0x10 */
    char pad_14[0xC];
    unsigned char initialized;              /* 0x20 */
    unsigned char widescreen;               /* 0x21 */
    char pad_22[0xE];
    int field_30;                           /* 0x30 */
    char pad_34[0x2C];
    int gifBufferSize;                      /* 0x60 */
    int vifBufferSize;                      /* 0x64 */
} AglGlobals;

extern AglGlobals gaglGlobals;
extern int _Initialize__3Agl(void);
extern void Initialize__13AglTextureMgr(void);
extern void Initialize__14AglMaterialMgr(void);
extern void Initialize__13AglSubMeshMgr(void);
extern void Initialize__14AglTopologyMgr(void);
extern void Initialize__10AglPrimMgr(void);
extern void Initialize__11AglLightMgr(void);
extern void Initialize__25AglDeferredDestructionMgr(void);
extern void Initialize__12AglRenderMgr(void);

int Initialize__3Agl(void)
{
    if (!_Initialize__3Agl()) {
        return 0;
    }
    if (gaglGlobals.widescreen) {
        gaglGlobals.aspect = 16.0f / 9.0f;
    } else {
        gaglGlobals.aspect = 4.0f / 3.0f;
    }
    gaglGlobals.field_30 = gaglGlobals.field_30 ? gaglGlobals.field_30 : 20;
    Initialize__13AglTextureMgr();
    Initialize__14AglMaterialMgr();
    Initialize__13AglSubMeshMgr();
    Initialize__14AglTopologyMgr();
    Initialize__10AglPrimMgr();
    Initialize__11AglLightMgr();
    Initialize__25AglDeferredDestructionMgr();
    Initialize__12AglRenderMgr();
    return 1;
}
