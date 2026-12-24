/* Register__19AglShaderProfileMgrR16AglShaderProfile -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the profile's own registration method, then appends the profile to the
 * manager's list and reports success. The method is static, so its only argument
 * is the profile.
 */

typedef struct AglShaderProfileVtbl {
    char pad_00[0x8];
    short delta;                                 /* 0x08 */
    char pad_0A[0x2];
    void (*fn)(void *self);                      /* 0x0C */
} AglShaderProfileVtbl;

typedef struct AglShaderProfile {
    char pad_00[0x1C];
    AglShaderProfileVtbl *vtbl;                  /* 0x1C */
} AglShaderProfile;

extern void Add__19AglShaderProfileMgrR16AglShaderProfile(AglShaderProfile *profile);

int Register__19AglShaderProfileMgrR16AglShaderProfile(AglShaderProfile *profile)
{
    profile->vtbl->fn((char *)profile + profile->vtbl->delta);
    Add__19AglShaderProfileMgrR16AglShaderProfile(profile);
    return 1;
}
