/* RenderRect__13AglLoadScreenRC5AVec4T1R10AgxTextureb -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a textured rectangle over the screen. Each corner vector holds the
 * position in x and y and the texture coordinates in z and w.
 */

typedef struct AVec4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec4;

struct AglLoadScreen;
typedef struct AgxTexture AgxTexture;

typedef struct AglVtxRGBA {
    unsigned char red;              /* 0x00 */
    unsigned char green;            /* 0x01 */
    unsigned char blue;             /* 0x02 */
    unsigned char alpha;            /* 0x03 */
} AglVtxRGBA;

typedef struct Vertex {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    AglVtxRGBA color;               /* 0x0C */
    float u;                        /* 0x10 */
    float v;                        /* 0x14 */
} Vertex;

/* A hashed name. The empty text member is inferred from the stack slot of the local only. */
typedef struct ApeHashStr {
    unsigned int hash;              /* 0x00 */
    char text[0];                   /* 0x04 */
} ApeHashStr;

typedef struct AglShader {
    const struct _AgxVertexShader *vertexShader;    /* 0x00 */
    struct _AgxPixelShader *pixelShader;            /* 0x04 */
} AglShader;

typedef struct AglShaderProfile {
    char pad_00[8];
    AglShader **shaders;            /* 0x08 */
} AglShaderProfile;

extern char D_FE_00128D20[];
extern void agxDisableAlphaBlend__Fv(void);
extern void agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp(int source, int dest, int op);
extern void agxSetZTestEnable__Fb(int enable);
extern void agxSetZWriteEnable__Fb(int enable);
extern void agxDisableAlphaTest__Fv(void);
extern void agxSetCullMode__F11AgxCullMode(int mode);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *key);
extern void agxVertexShaderSet__FRCP16_AgxVertexShader(const struct _AgxVertexShader *const *shader);
extern void agxPixelShaderSet__FRP15_AgxPixelShader(struct _AgxPixelShader **shader);
extern void agxSetOrthoMatrix__Fffffffi(float left, float right, float bottom, float top, float zNear, float zFar, int index);
extern void agxTextureSamplerSet__FiR10AgxTexture(int index, AgxTexture *texture);
extern void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int index, int wrapS, int wrapT);
extern void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int index, int minFilter, int magFilter, int mipFilter);
extern void Set__10AglVtxRGBAUcUcUcUc(AglVtxRGBA *self, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
extern void Set__10AglVtxRGBARC10AglVtxRGBA(AglVtxRGBA *self, const AglVtxRGBA *other);
extern struct AgxVertexDecl *GetVertexDecl__10AglPrimMgrb(int enable);
extern void agxDrawPrimitiveUP__F11AgxPrimTypeUiPvP13AgxVertexDecl(int type, unsigned int count, void *vertices, struct AgxVertexDecl *decl);

static __inline__ AglShader *FindShader(const char *name)
{
    ApeHashStr key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    return Find__16AglShaderProfileRC10ApeHashStr(&key)->shaders[0];
}

static __inline__ Vertex *ConstructVertex(Vertex *self)
{
    return self;
}

static __inline__ Vertex *ConstructVertices(Vertex *self, int last)
{
    Vertex *vertex = self;

    for (; last != -1; last--) {
        ConstructVertex(vertex);
        vertex++;
    }
    return self;
}

static __inline__ void SetColor(AglVtxRGBA *self, int red, int green, int blue, int alpha)
{
    AglVtxRGBA color;

    Set__10AglVtxRGBAUcUcUcUc(&color, red, green, blue, alpha);
    Set__10AglVtxRGBARC10AglVtxRGBA(self, &color);
}

void RenderRect__13AglLoadScreenRC5AVec4T1R10AgxTextureb(struct AglLoadScreen *self, const AVec4 *topLeft, const AVec4 *bottomRight, AgxTexture *texture, int opaque)
{
    AglShader *shader;

    if (opaque)
        agxDisableAlphaBlend__Fv();
    else
        agxSetAlphaBlend__F12AgxBlendModeT010AgxBlendOp(4, 5, 0);
    agxSetZTestEnable__Fb(0);
    agxSetZWriteEnable__Fb(0);
    agxDisableAlphaTest__Fv();
    agxSetCullMode__F11AgxCullMode(2);
    shader = FindShader(D_FE_00128D20);
    agxVertexShaderSet__FRCP16_AgxVertexShader(&shader->vertexShader);
    agxPixelShaderSet__FRP15_AgxPixelShader(&shader->pixelShader);
    agxSetOrthoMatrix__Fffffffi(0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 50.0f, 0);
    agxTextureSamplerSet__FiR10AgxTexture(0, texture);
    agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(0, 1, 1);
    agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(0, 1, 1, 0);
    {
        Vertex vertices[4];

        ConstructVertices(vertices, 3);

        vertices[0].x = topLeft->x;
        vertices[0].y = topLeft->y;
        vertices[0].z = -1.0f;
        vertices[0].u = topLeft->z;
        vertices[0].v = topLeft->w;
        SetColor(&vertices[0].color, 255, 255, 255, 255);

        vertices[1].x = bottomRight->x;
        vertices[1].y = topLeft->y;
        vertices[1].z = -1.0f;
        vertices[1].u = bottomRight->z;
        vertices[1].v = topLeft->w;
        SetColor(&vertices[1].color, 255, 255, 255, 255);

        vertices[2].x = topLeft->x;
        vertices[2].y = bottomRight->y;
        vertices[2].z = -1.0f;
        vertices[2].u = topLeft->z;
        vertices[2].v = bottomRight->w;
        SetColor(&vertices[2].color, 255, 255, 255, 255);

        vertices[3].x = bottomRight->x;
        vertices[3].y = bottomRight->y;
        vertices[3].z = -1.0f;
        vertices[3].u = bottomRight->z;
        vertices[3].v = bottomRight->w;
        SetColor(&vertices[3].color, 255, 255, 255, 255);

        agxDrawPrimitiveUP__F11AgxPrimTypeUiPvP13AgxVertexDecl(4, 4, vertices, GetVertexDecl__10AglPrimMgrb(0));
    }
}
