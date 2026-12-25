/* LoadProfiles__19AglShaderProfileMgr -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers every shader profile of the null-terminated profile table.
 * The result of each registration is not used.
 */

typedef struct AglShaderProfile AglShaderProfile;

extern AglShaderProfile *gxglShaderProfilesTable[];
extern int Register__19AglShaderProfileMgrR16AglShaderProfile(AglShaderProfile *profile);

int LoadProfiles__19AglShaderProfileMgr(void)
{
    AglShaderProfile **entry = gxglShaderProfilesTable;

    while (*entry != 0) {
        Register__19AglShaderProfileMgrR16AglShaderProfile(*entry);
        entry++;
    }
    return 1;
}
