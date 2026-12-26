/* BeginMaterial__Q217Shader_ScreenWarp20AglShader_ScreenWarpP11AglMaterial -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the two waves of the screen warp from the material parameters: the
 * phases follow the elapsed time, the amplitudes the width of the screen.
 *
 * The retail code runs an empty construction loop over the two waves and never
 * uses the finished waves; both are kept.
 */

typedef struct AVec4 { float x, y, z, w; } AVec4;

/* One word of the parameter table of a material. */
typedef union ShaderParam {
    unsigned int word;
    float value;
} ShaderParam;

typedef struct AglMaterial {
    char pad_00[0x8C];
    ShaderParam *shaderData;                /* 0x8C */
} AglMaterial;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} AglGlobals;

extern float _18AglMaterialAnimMgr$s_elapsedTime;
extern ShaderParam _15AglMaterialBase$s_nullShaderParam;
extern AglGlobals gaglGlobals;

/* One parameter, or the shared null parameter when the material has no table. */
static __inline__ ShaderParam GetParam(const AglMaterial *material, int index)
{
    const ShaderParam *param;

    if (material->shaderData != 0) {
        param = &material->shaderData[index];
    } else {
        param = &_15AglMaterialBase$s_nullShaderParam;
    }
    return *param;
}

static __inline__ float *At(AVec4 *v, int index)
{
    return &v->x + index;
}

/* The default constructor of a vector leaves it as it is. */
static __inline__ AVec4 *ConstructVec4(AVec4 *v)
{
    return v;
}

static __inline__ AVec4 *ConstructVec4Array(AVec4 *array, int last)
{
    AVec4 *v = array;

    while (last != -1) {
        ConstructVec4(v);
        v++;
        last--;
    }
    return array;
}

void BeginMaterial__Q217Shader_ScreenWarp20AglShader_ScreenWarpP11AglMaterial(void *self, AglMaterial *material)
{
    AVec4 waves[2];
    float time = _18AglMaterialAnimMgr$s_elapsedTime;
    float one;

    ConstructVec4Array(waves, 1);
    one = 1.0f;
    *At(&waves[0], 0) = time * GetParam(material, 0).value;
    *At(&waves[0], 1) = time * GetParam(material, 1).value;
    *At(&waves[0], 2) = GetParam(material, 2).value;
    waves[0].w = one;
    *At(&waves[1], 0) = time * GetParam(material, 3).value;
    *At(&waves[1], 1) = time * GetParam(material, 4).value;
    *At(&waves[1], 2) = GetParam(material, 5).value;
    waves[1].w = one;
    waves[0].z *= 640.0f / gaglGlobals.width;
    waves[1].z *= 640.0f / gaglGlobals.width;
}
