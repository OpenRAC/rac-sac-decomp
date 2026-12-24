/* Find__16AglShaderProfileRC10ApeHashStr -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks the shader profile up by its name in the profile manager.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

struct ApeHashStr;
struct AglShaderProfile;

extern struct AglShaderProfile *Find__19AglShaderProfileMgrRC10ApeHashStr(const struct ApeHashStr *name);

struct AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const struct ApeHashStr *name)
{
    return Find__19AglShaderProfileMgrRC10ApeHashStr(name);
}
