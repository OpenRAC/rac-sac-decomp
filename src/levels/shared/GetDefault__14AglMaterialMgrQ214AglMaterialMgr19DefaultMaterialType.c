/* GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns one of the default materials, and creates it when it is asked for the first time.
 */

typedef struct ApeHashStr {
    unsigned int hash;
} ApeHashStr;

typedef struct AglRenderState {
    long words[2];
    unsigned long alpha;
} AglRenderState;

typedef struct AglMaterialBase {
    char pad0[0x58];
    AglRenderState state;
} AglMaterialBase;

struct AglTexture;
struct AglShaderProfile;
extern AglMaterialBase *D_FE_002252C8[];
extern const char D_FE_00128D00[];
extern const char D_FE_00128D08[];
extern const char D_FE_00128D10[];
extern const char D_FE_00128D20[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern struct AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *name);
extern struct AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern AglMaterialBase *Create__14AglMaterialMgrP16AglShaderProfile(struct AglShaderProfile *profile);
extern void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterialBase *material, struct AglTexture *texture);
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(AglRenderState *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const AglRenderState *state);
extern void SetPass2ALPHA__14AglRenderStateUi(AglRenderState *state, unsigned int alpha);

static __inline__ void SetAlpha(AglRenderState *state, unsigned long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

AglMaterialBase *GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType(unsigned int type)
{
    if (D_FE_002252C8[type] == 0) {
        struct AglShaderProfile *profile;
        struct AglTexture *texture = 0;
        AglRenderState *state;
        ApeHashStr name;

        switch (type) {
        case 0:
        default:
            name.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D00);
            profile = Find__16AglShaderProfileRC10ApeHashStr(&name);
            break;
        case 1:
            name.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D08);
            profile = Find__16AglShaderProfileRC10ApeHashStr(&name);
            texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
            break;
        case 2:
            name.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D08);
            profile = Find__16AglShaderProfileRC10ApeHashStr(&name);
            texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(1);
            break;
        case 3:
            name.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D10);
            profile = Find__16AglShaderProfileRC10ApeHashStr(&name);
            break;
        case 4:
            name.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D20);
            profile = Find__16AglShaderProfileRC10ApeHashStr(&name);
            texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
            break;
        case 5:
            name.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D20);
            profile = Find__16AglShaderProfileRC10ApeHashStr(&name);
            texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(1);
            break;
        }
        D_FE_002252C8[type] = Create__14AglMaterialMgrP16AglShaderProfile(profile);
        if (texture != 0)
            AddTexture__15AglMaterialBaseP10AglTexture(D_FE_002252C8[type], texture);
        state = &D_FE_002252C8[type]->state;
        SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, 2);
        SetAlpha(state, 0x44);
    }
    return D_FE_002252C8[type];
}
