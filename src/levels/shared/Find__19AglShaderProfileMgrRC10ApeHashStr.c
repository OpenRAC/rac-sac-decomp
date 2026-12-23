/* Find__19AglShaderProfileMgrRC10ApeHashStr -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the registered shader profile whose name hash equals the given one,
 * or 0 when there is none.
 */
typedef struct ApeHashStr {
    unsigned int hash;              /* 0x00 */
} ApeHashStr;

typedef struct AglShaderProfile {
    char pad_00[0x04];
    ApeHashStr name;                /* 0x04 */
} AglShaderProfile;

typedef struct AglShaderProfileList {
    AglShaderProfile **elements;    /* 0x00 */
    unsigned short count;           /* 0x04 */
} AglShaderProfileList;

extern AglShaderProfileList _19AglShaderProfileMgr$s_profileList;

AglShaderProfile *Find__19AglShaderProfileMgrRC10ApeHashStr(const ApeHashStr *name)
{
    unsigned int i;

    for (i = 0; i < _19AglShaderProfileMgr$s_profileList.count; i++) {
        AglShaderProfile *profile = _19AglShaderProfileMgr$s_profileList.elements[i];

        if (profile->name.hash == name->hash) {
            return profile;
        }
    }
    return 0;
}
