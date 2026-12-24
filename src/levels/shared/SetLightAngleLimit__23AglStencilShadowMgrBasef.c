/* SetLightAngleLimit__23AglStencilShadowMgrBasef -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the cosine of the light angle limit, given in degrees.
 */

extern float cosf(float x);
extern float _23AglStencilShadowMgrBase$s_LightCosAngleLimit;

void SetLightAngleLimit__23AglStencilShadowMgrBasef(float degrees)
{
    _23AglStencilShadowMgrBase$s_LightCosAngleLimit = cosf(degrees * (3.14159265f * (1.0f / 180.0f)));
}
