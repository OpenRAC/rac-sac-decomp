/* SetRenderObj__17AglEmitPropertiesP11AglMaterial -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the particles sprites drawn with a material: takes their proportions
 * from its texture and gives the material the sprite particle shader.
 * Two more name hashes are computed and stored on the first call; this function
 * does not read them, as in the retail code.
 */

typedef unsigned int u32;

typedef struct ApeHashStr {
    u32 hash;
} ApeHashStr;

typedef union ShaderParam {
    u32 word;
    float value;
} ShaderParam;

typedef struct AglShaderProfile AglShaderProfile;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct AglMaterial {
    short refCount;                         /* 0x00 */
    char pad_02[0xE];
    AglShaderProfile *profile;              /* 0x10 */
    AglTexture *texture[5];                 /* 0x14 */
    char pad_28[0x3C];
    unsigned short cullMode;                /* 0x64 */
    char pad_66[0x26];
    ShaderParam *shaderData;                /* 0x8C */
} AglMaterial;

typedef struct AglEmitProperties {
    char pad_00[0x3C];
    int renderObjType;                      /* 0x3C */
    AglMaterial *renderObj;                 /* 0x40 */
    float aspectX;                          /* 0x44 */
    float aspectY;                          /* 0x48 */
    float shaderParam[2];                   /* 0x4C */
} AglEmitProperties;

extern ShaderParam _15AglMaterialBase$s_nullShaderParam;
extern u32 GenerateHash32__7ApeHashPCc(const char *text);
extern AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *key);
extern const char D_FE_001296F8[];
extern const char D_FE_00129708[];
extern const char D_FE_00129720[];
extern AglShaderProfile *D_FE_002252F8;
extern int D_FE_002252FC;
extern u32 D_FE_00225300;
extern int D_FE_00225304;
extern u32 D_FE_00225308;
extern int D_FE_0022530C;

static __inline__ ShaderParam GetShaderParam(const AglMaterial *material, u32 index)
{
    const ShaderParam *param;

    if (material->shaderData) {
        param = &material->shaderData[index];
    } else {
        param = &_15AglMaterialBase$s_nullShaderParam;
    }
    return *param;
}

static __inline__ void CopyShaderParam(float *out, const AglMaterial *material, u32 index)
{
    *out = GetShaderParam(material, index).value;
}

static __inline__ float GetWidth(const AglTexture *texture)
{
    return texture->width;
}

static __inline__ float GetHeight(const AglTexture *texture)
{
    return texture->height;
}

static __inline__ AglShaderProfile *FindProfile(const char *name)
{
    ApeHashStr key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    return Find__16AglShaderProfileRC10ApeHashStr(&key);
}

void SetRenderObj__17AglEmitPropertiesP11AglMaterial(AglEmitProperties *self, AglMaterial *material)
{
    AglTexture *texture;
    int width;
    int height;
    float size;

    self->renderObj = material;
    material->refCount++;
    self->renderObjType = 0;
    material->cullMode = 2;
    texture = material->texture[0];
    width = texture->width;
    height = texture->height;
    size = width > height ? width : height;
    self->aspectX = GetWidth(texture) / size;
    self->aspectY = GetHeight(texture) / size;
    CopyShaderParam(&self->shaderParam[0], material, 0);
    CopyShaderParam(&self->shaderParam[1], material, 1);
    if (!D_FE_002252FC) {
        D_FE_002252F8 = FindProfile(D_FE_001296F8);
        D_FE_002252FC = 1;
    }
    if (!D_FE_00225304) {
        D_FE_00225300 = GenerateHash32__7ApeHashPCc(D_FE_00129708);
        D_FE_00225304 = 1;
    }
    if (!D_FE_0022530C) {
        D_FE_00225308 = GenerateHash32__7ApeHashPCc(D_FE_00129720);
        D_FE_0022530C = 1;
    }
    if (material->profile != D_FE_002252F8) {
        material->profile = D_FE_002252F8;
    }
}
