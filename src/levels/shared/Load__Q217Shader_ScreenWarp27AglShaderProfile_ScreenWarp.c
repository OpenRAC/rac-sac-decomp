/* Load__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarp -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two shaders of the screen warp profile and adds them to the profile.
 */

struct AglShaderVTable;

typedef struct AglShader {
    char pad_00[8];
    const struct AglShaderVTable *vtable;   /* 0x08 */
} AglShader;

typedef struct AglShaderArray {
    AglShader **items;              /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
} AglShaderArray;

typedef struct AglShaderProfile {
    char pad_00[8];
    AglShaderArray shaders;         /* 0x08 */
} AglShaderProfile;

extern const struct AglShaderVTable _vt$Q217Shader_ScreenWarp20AglShader_ScreenWarp;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglShader *__13AglShaderBase(AglShader *self);

extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(AglShaderArray *self,
                                                         AglShader *const *shader);

static __inline__ AglShader *CreateScreenWarpShader(void)
{
    AglShader *shader = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglShader), 0, 16);

    __13AglShaderBase(shader);
    shader->vtable = &_vt$Q217Shader_ScreenWarp20AglShader_ScreenWarp;
    return shader;
}

/* The profile takes a shader from its caller. */
static __inline__ void AddShader(AglShaderProfile *self, AglShader *shader)
{
    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &shader);
}

void Load__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarp(AglShaderProfile *self)
{
    AddShader(self, CreateScreenWarpShader());
    AddShader(self, CreateScreenWarpShader());
}
