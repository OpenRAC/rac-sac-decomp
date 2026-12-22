/* Find__12ApeSplineMgrUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks the entry up in the manager's static map through ApeTBinMap Find;
 * the entry address is the one the argument carries.
 *
 * Adapted from src/levels/shared/Add__19AglShaderProfileMgrR16AglShaderProfile.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

typedef void AglShaderProfile;

extern void Find__t10ApeTBinMap2ZUiZP9ApeSplineRCUi(
    void *list, AglShaderProfile *const *elem);
extern void *_12ApeSplineMgr$s_map;

void Find__12ApeSplineMgrUi(void *self,
                                                    AglShaderProfile const *profile)
{
    AglShaderProfile *entry = (AglShaderProfile *)self;

    Find__t10ApeTBinMap2ZUiZP9ApeSplineRCUi(
        &_12ApeSplineMgr$s_map, &entry);
}
