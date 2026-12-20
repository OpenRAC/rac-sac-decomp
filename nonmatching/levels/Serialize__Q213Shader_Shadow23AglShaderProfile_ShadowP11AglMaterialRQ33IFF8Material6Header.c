/* Serialize__Q213Shader_Shadow23AglShaderProfile_ShadowP11AglMaterialRQ33IFF8Material6Header -- 60 bytes. FE.REL 0x0EFE58 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement, but only through a
 * construct the rules do not accept.
 * No mismatch: this attempt matches exactly. The match rests on a
 * four-element unsigned array of which only the first element is used,
 * which keeps a dead store of the hash to the stack that the retail body
 * also contains. Plain alternatives, a scalar local or a four-byte struct,
 * were found to drop that store. Mismatch class if cleaned: dead-store
 * elimination.
 *
 * Computes the name hash of the shadow shader profile, stores it into the
 * material header, and returns zero.
 *
 * Reopen when evidence shows what the original local was (for example a
 * sibling Serialize source with a real sixteen-byte hash or key buffer, or
 * a type layout for the hash helper), so the stack slot can be justified by
 * actual code rather than padding.
 */

struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader {
    unsigned char pad_00[0x50];
    unsigned int hash_50;       /* 0x50 */
};

extern unsigned int GenerateHash32__7ApeHashPCc(const char *name);
extern char D_FE_00136810[];

int Serialize__Q213Shader_Shadow23AglShaderProfile_ShadowP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    unsigned int hash[4];

    hash[0] = GenerateHash32__7ApeHashPCc(D_FE_00136810);
    header->hash_50 = hash[0];
    return 0;
}
