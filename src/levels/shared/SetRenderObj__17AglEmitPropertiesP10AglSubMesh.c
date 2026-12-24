/* SetRenderObj__17AglEmitPropertiesP10AglSubMesh -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a mesh the render object of the emitter and gives its material the
 * shader profile for geometry particles.
 *
 * As in the original code, the hashes of "ParticleMaterial" and "SprParticle" are
 * set up here but never read by this function.
 */

typedef struct ApeHashStr {
    unsigned int hash;                      /* 0x00 */
} ApeHashStr;

typedef struct AglShaderProfile AglShaderProfile;

typedef struct AglMaterial {
    char pad_00[0x10];
    AglShaderProfile *profile;              /* 0x10 */
} AglMaterial;

typedef struct AglSubMesh {
    unsigned short refCount;                /* 0x00 */
    char pad_02[0xE];
    AglMaterial *material;                  /* 0x10 */
} AglSubMesh;

typedef struct AglEmitProperties {
    char pad_00[0x3C];
    int renderType;                         /* 0x3C */
    AglSubMesh *renderObj;                  /* 0x40 */
} AglEmitProperties;

typedef struct StaticGuard {
    int done;                               /* 0x00 */
} StaticGuard;

/* Function statics, each with the flag that says it has been set up. */
extern AglShaderProfile *D_FE_00225310;
extern StaticGuard D_FE_00225314;
extern ApeHashStr D_FE_00225318;
extern StaticGuard D_FE_0022531C;
extern ApeHashStr D_FE_00225320;
extern StaticGuard D_FE_00225324;

extern const char D_FE_00129720[];          /* "GeoParticle" */
extern const char D_FE_00129708[];          /* "ParticleMaterial" */
extern const char D_FE_001296F8[];          /* "SprParticle" */

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *key);

static __inline__ ApeHashStr HashStr(const char *text)
{
    ApeHashStr key;

    key.hash = GenerateHash32__7ApeHashPCc(text);
    return key;
}

static __inline__ AglShaderProfile *FindProfile(const char *name)
{
    ApeHashStr key = HashStr(name);

    return Find__16AglShaderProfileRC10ApeHashStr(&key);
}

void SetRenderObj__17AglEmitPropertiesP10AglSubMesh(AglEmitProperties *self, AglSubMesh *mesh)
{
    self->renderObj = mesh;
    self->renderType = 1;
    mesh->refCount++;
    if (!D_FE_00225314.done) {
        D_FE_00225310 = FindProfile(D_FE_00129720);
        D_FE_00225314.done = 1;
    }
    if (!D_FE_0022531C.done) {
        D_FE_00225318 = HashStr(D_FE_00129708);
        D_FE_0022531C.done = 1;
    }
    if (!D_FE_00225324.done) {
        D_FE_00225320 = HashStr(D_FE_001296F8);
        D_FE_00225324.done = 1;
    }
    if (self->renderObj->material->profile != D_FE_00225310) {
        self->renderObj->material->profile = D_FE_00225310;
    }
}
