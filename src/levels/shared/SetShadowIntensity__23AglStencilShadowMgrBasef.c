/* SetShadowIntensity__23AglStencilShadowMgrBasef -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the shadow intensity, clamped to the range 0 to 1.
 */

extern float D_FE_00226418;
extern float ApeClamp__H3ZfZfZf_RCX01RCX11RCX21_X01(const float *value, const float *minimum, const float *maximum);

void SetShadowIntensity__23AglStencilShadowMgrBasef(float intensity)
{
    float minimum = 0.0f;
    float maximum = 1.0f;

    D_FE_00226418 = ApeClamp__H3ZfZfZf_RCX01RCX11RCX21_X01(&intensity, &minimum, &maximum);
}
