/* Find__19AglShaderProfileMgrRC10ApeHashStr -- 76 bytes. FE.REL 0x06ED30 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2; 4 of 19 words differ.
 * Loop, compare and return order match, but the register used for the list
 * base address (high and low halves) differs from retail, and so do the
 * count and entries loads that depend on it. Mismatch class: register
 * allocation of the list base.
 *
 * Scans the static shader profile list for a profile whose hash equals the
 * key's hash and returns it, or null when the list is empty or nothing
 * matches.
 *
 * Reopen without the list pointer local, reading the count and the entries
 * directly from the global, so the address is materialised in the register
 * retail uses.
 */
typedef struct ApeHashStr {
    unsigned int hash;              /* 0x00 */
} ApeHashStr;

typedef struct AglShaderProfile {
    char pad_00[0x04];
    unsigned int hash;              /* 0x04 */
} AglShaderProfile;

typedef struct AglShaderProfileList {
    AglShaderProfile **entries;     /* 0x00 */
    unsigned short count;           /* 0x04 */
} AglShaderProfileList;

extern AglShaderProfileList _19AglShaderProfileMgr$s_profileList;

AglShaderProfile *Find__19AglShaderProfileMgrRC10ApeHashStr(const ApeHashStr *key)
{
    AglShaderProfileList *list;
    unsigned int i;
    unsigned int count;
    unsigned int hash;
    AglShaderProfile **entries;

    list = &_19AglShaderProfileMgr$s_profileList;
    i = 0;
    if (list->count != 0) {
        count = list->count;
        hash = key->hash;
        entries = list->entries;
        do {
            AglShaderProfile *profile = *entries;
            if (profile->hash == hash) {
                return profile;
            }
            i++;
            entries++;
        } while (i < count);
    }
    return 0;
}
