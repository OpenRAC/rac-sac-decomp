/* Load__Q218Shader_GeoParticle28AglShaderProfile_GeoParticle -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the geometry particle shader and adds it to the profile's shaders.
 */

typedef struct AglShader {
    char pad_00[8];
    const void *vtable;             /* 0x08 */
} AglShader;

typedef struct AglShaderArray {
    AglShader **items;
    unsigned short count;
    unsigned short capacity;
} AglShaderArray;

typedef struct AglShaderProfile {
    char pad_00[8];
    AglShaderArray shaders;         /* 0x08 */
} AglShaderProfile;

extern const char _vt$Q218Shader_GeoParticle21AglShader_GeoParticle[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglShader *__13AglShaderBase(AglShader *self);

extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(AglShaderArray *self,
                                                         AglShader *const *shader);

static __inline__ AglShader *CreateShader(void)
{
    AglShader *shader = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglShader), 0, 16);

    __13AglShaderBase(shader);
    shader->vtable = _vt$Q218Shader_GeoParticle21AglShader_GeoParticle;
    return shader;
}

void Load__Q218Shader_GeoParticle28AglShaderProfile_GeoParticle(AglShaderProfile *self)
{
    AglShader *shader = CreateShader();

    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &shader);
}
