/* Initialize a shader profile's identity and embedded shader array. */

struct ApeAllocator;

struct ShaderArray {
    void *items;
    unsigned short count;
    unsigned short capacity;
    unsigned int flags;
    unsigned short elementSize;
    struct ApeAllocator *allocator;
};

struct ShaderProfile {
    const char *name;
    unsigned int hash;
    struct ShaderArray shaders;
    const void *vtable;
};

extern char D_FE_137558[];
extern unsigned char D_FE_10FFC8[];
extern unsigned char D_FE_10F908[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct ShaderArray *self, unsigned int capacity, struct ApeAllocator *allocator, int clear);

static __inline__ void InitializeShaderArray(struct ShaderArray *array)
{
    array->items = 0;
    array->elementSize = 4;
    array->count = 0;
    array->capacity = 0;
    array->flags = 0;
    array->allocator = 0;
}

struct ShaderProfile *__Q222Shader_SAC_Environment32AglShaderProfile_SAC_Environment(struct ShaderProfile *self)
{
    self->name = D_FE_137558;
    self->vtable = D_FE_10FFC8;
    self->hash = GenerateHash32__7ApeHashPCc(self->name);
    InitializeShaderArray(&self->shaders);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->shaders, 2, 0, 0);
    self->vtable = D_FE_10F908;
    return self;
}
