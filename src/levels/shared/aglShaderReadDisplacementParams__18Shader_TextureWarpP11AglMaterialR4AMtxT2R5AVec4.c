/* aglShaderReadDisplacementParams__18Shader_TextureWarpP11AglMaterialR4AMtxT2R5AVec4 -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the two scrolling and rotating texture matrices of a texture-warp
 * material from its shader parameters and the current time, and reads its two
 * displacement amounts.
 */

typedef struct AVec3 {
    float x __attribute__((aligned(16)));
    float y;
    float z;
} AVec3;

typedef struct AVec4 {
    float x __attribute__((aligned(16)));
    float y;
    float z;
    float w;
} AVec4;

typedef struct AMtx {
    AVec3 row0;                 /* 0x00 */
    AVec3 row1;                 /* 0x10 */
    AVec3 row2;                 /* 0x20 */
    AVec3 row3;                 /* 0x30 */
} AMtx;

typedef union ShaderParam {
    unsigned int u;
    float f;
} ShaderParam;

typedef struct AglMaterial {
    char pad_00[0x8C];
    ShaderParam *shaderData;    /* 0x8C */
} AglMaterial;

typedef struct ApeTime {
    char pad_00[0x10];
    float time;                 /* 0x10 */
} ApeTime;

extern ShaderParam _15AglMaterialBase$s_nullShaderParam;
extern const AVec3 _10AVec3Const$UNIT_Z;
extern ApeTime *Inst__3Ape(void);
extern void MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *out, const AVec3 *axis, float angle);
extern void Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *matrix);
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);

static __inline__ ShaderParam *GetShaderParam(AglMaterial *self, unsigned int index)
{
    if (self->shaderData)
        return &self->shaderData[index];
    else
        return &_15AglMaterialBase$s_nullShaderParam;
}

static __inline__ ShaderParam ReadShaderParam(AglMaterial *self, unsigned int index)
{
    return *GetShaderParam(self, index);
}

static __inline__ void ReadFloat(AglMaterial *self, unsigned int index, float *out)
{
    *out = ReadShaderParam(self, index).f;
}

static __inline__ void Set(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void aglShaderReadDisplacementParams__18Shader_TextureWarpP11AglMaterialR4AMtxT2R5AVec4(
    AglMaterial *material, AMtx *first, AMtx *second, AVec4 *amount)
{
    AVec3 scroll;
    AVec3 scale;
    float time = Inst__3Ape()->time;
    float x;
    float y;

    x = GetShaderParam(material, 6)->f;
    y = GetShaderParam(material, 7)->f;
    Set(&scale, x, y, 0.0f);

    Set(&scroll, time * ReadShaderParam(material, 0).f, time * ReadShaderParam(material, 1).f, 0.0f);
    MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(first, &_10AVec3Const$UNIT_Z, GetShaderParam(material, 8)->f);
    Mul__5AVec3RC4AMtx(&scroll, first);
    scroll.x -= (float)(int)scroll.x;
    scroll.y -= (float)(int)scroll.y;
    PreScale__4AMtxRC5AVec3(first, &scale);
    first->row2 = scroll;

    Set(&scroll, time * ReadShaderParam(material, 3).f, time * ReadShaderParam(material, 4).f, 0.0f);
    MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(second, &_10AVec3Const$UNIT_Z, GetShaderParam(material, 9)->f);
    Mul__5AVec3RC4AMtx(&scroll, second);
    scroll.x -= (float)(int)scroll.x;
    scroll.y -= (float)(int)scroll.y;
    PreScale__4AMtxRC5AVec3(second, &scale);
    second->row2 = scroll;

    ReadFloat(material, 2, &amount->x);
    ReadFloat(material, 5, &amount->y);
    amount->z = 0.0f;
    amount->w = 0.0f;
}
