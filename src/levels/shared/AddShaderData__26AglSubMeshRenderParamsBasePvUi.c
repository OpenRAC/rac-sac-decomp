/* AddShaderData__26AglSubMeshRenderParamsBasePvUi -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches shader data to the render parameters. Data outside the render buffer of
 * the frame is copied into it first.
 */

typedef struct AglRenderBuffer {
    char pad_00[0x10];
    char *current;                  /* 0x10 */
    char *start;                    /* 0x14 */
    char *end;                      /* 0x18 */
} AglRenderBuffer;

typedef struct AglSubMeshRenderParamsBase {
    char pad_00[0x4C];
    void *shaderData;               /* 0x4C */
    unsigned long long unk_50 : 35; /* 0x50 */
    unsigned long long shaderDataSize : 4;
    unsigned long long unk_54 : 25;
} AglSubMeshRenderParamsBase;

extern AglRenderBuffer _15AglRenderBuffer$s_renderBuf;
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void *memcpy(void *dst, const void *src, unsigned int size);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool Contains(const AglRenderBuffer *self, const void *data)
{
    Bool result;

    result.value = (char *)data >= self->start && (char *)data < self->end;
    return result;
}

static __inline__ void *AllocData(AglRenderBuffer *self, unsigned int size)
{
    unsigned int aligned = ApeAlign__H1ZUi_X01Ui_X01(size, 0x10);
    char *data = self->current;

    self->current = data + aligned;
    return data;
}

void AddShaderData__26AglSubMeshRenderParamsBasePvUi(AglSubMeshRenderParamsBase *self, void *data, unsigned int size)
{
    AglRenderBuffer *buffer = &_15AglRenderBuffer$s_renderBuf;

    if (Contains(buffer, data).value) {
        self->shaderData = data;
        self->shaderDataSize = size;
    } else {
        void *copy = AllocData(buffer, size);

        self->shaderData = copy;
        self->shaderDataSize = size;
        memcpy(copy, data, size);
    }
}
