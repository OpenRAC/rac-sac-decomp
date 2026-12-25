/* DISPLAY_SetupProjection__Fffff -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the vertical field of view in degrees and the near plane, limited to
 * 0 to 1.99, to the render target, then builds the projection matrix from the two
 * angles and the two planes. The limit against 1.99
 * is tested twice, because MAX evaluates its MIN argument again.
 */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct McpGlobals {
    char pad_0[0x1C094];
    void *renderTarget;   /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *p;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern MATRIX4 g_display_ProjMtx;

extern void SetFOV__19AglRenderTargetBasef(void *target, float fov);
extern void SetNearZClip__19AglRenderTargetBasef(void *target, float nearZ);
extern void func_FE_00D650(MATRIX4 *out, float fovX, float fovY, float nearZ, float farZ);

static __inline__ float Clamp(float v, float lo, float hi)
{
    return MAX(MIN(v, hi), lo);
}

void DISPLAY_SetupProjection__Fffff(float fovX, float fovY, float nearZ, float farZ)
{
    SetFOV__19AglRenderTargetBasef(g_pMcpGlobals.p->renderTarget, fovY * 180.0f / 3.14159274f);
    nearZ = Clamp(nearZ, 0.0f, 1.99f);
    SetNearZClip__19AglRenderTargetBasef(g_pMcpGlobals.p->renderTarget, nearZ);
    func_FE_00D650(&g_display_ProjMtx, fovX, fovY, nearZ, farZ);
}
