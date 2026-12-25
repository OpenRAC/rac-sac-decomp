/* Serialize__19AglShaderProfileMgrP11AglMaterialRQ33IFF8Material6Header -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the shader profile named by the material header, or the diffuse
 * one, and lets it read the material. A profile that refuses without
 * naming another one is replaced by the diffuse profile and the search is
 * repeated.
 * The loop is left at once when the profile accepts the material, and its
 * result is tested a second time, without need, at the end of the loop.
 */

typedef struct AglMaterial AglMaterial;
typedef struct AglShaderProfile AglShaderProfile;

typedef struct ApeHashStr {
    unsigned int hash;          /* 0x00 */
} ApeHashStr;

typedef struct MaterialHeader {
    char pad_00[0x50];
    ApeHashStr shader;          /* 0x50 */
} MaterialHeader;

typedef struct AglShaderProfileVtbl {
    char pad_00[0x10];
    short serializeDelta;       /* 0x10 */
    short pad_12;
    int (*serialize)(void *self, AglMaterial *material, MaterialHeader *header); /* 0x14 */
} AglShaderProfileVtbl;

struct AglShaderProfile {
    char pad_00[0x1C];
    const AglShaderProfileVtbl *vtbl; /* 0x1C */
};

extern char D_FE_00128D08[];
extern ApeHashStr D_FE_002252E0;
extern int D_FE_002252E4;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern AglShaderProfile *Find__19AglShaderProfileMgrRC10ApeHashStr(const ApeHashStr *name);

static __inline__ void SetHash(ApeHashStr *self, const char *text)
{
    self->hash = GenerateHash32__7ApeHashPCc(text);
}

static __inline__ int IsSameHash(const ApeHashStr *a, const ApeHashStr *b)
{
    return a->hash == b->hash;
}

static __inline__ int HasFailed(int result)
{
    return result == 0;
}

AglShaderProfile *Serialize__19AglShaderProfileMgrP11AglMaterialRQ33IFF8Material6Header(AglMaterial *material, MaterialHeader *header)
{
    AglShaderProfile *profile;
    ApeHashStr previous;
    int done;

    if (D_FE_002252E4 == 0) {
        SetHash(&D_FE_002252E0, D_FE_00128D08);
        D_FE_002252E4 = 1;
    }
    do {
        ApeHashStr name;

        name = header->shader;
        profile = Find__19AglShaderProfileMgrRC10ApeHashStr(&name);
        if (profile == 0) {
            profile = Find__19AglShaderProfileMgrRC10ApeHashStr(&D_FE_002252E0);
        }
        previous = header->shader;
        done = profile->vtbl->serialize((char *)profile + profile->vtbl->serializeDelta, material, header);
        if (!HasFailed(done)) {
            break;
        }
        if (IsSameHash(&previous, &header->shader)) {
            header->shader = D_FE_002252E0;
        }
    } while (!done);
    return profile;
}
