/* Create__16AglRenderSurfacePP11_AgxSurfaceT1P10AglTexture -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the new surface.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

typedef struct _AgxSurface _AgxSurface;
typedef struct AglTexture AglTexture;

void *Create__20AglRenderSurfaceBasePP11_AgxSurfaceT1P10AglTexture(
    _AgxSurface **agxSurface, _AgxSurface **agxSurface2, AglTexture *aglTexture);

void *Create__16AglRenderSurfacePP11_AgxSurfaceT1P10AglTexture(
    _AgxSurface **agxSurface, _AgxSurface **agxSurface2, AglTexture *aglTexture)
{
    return Create__20AglRenderSurfaceBasePP11_AgxSurfaceT1P10AglTexture(agxSurface, agxSurface2, aglTexture);
}
