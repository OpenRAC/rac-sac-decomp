/* __16AglPostProcBloom -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a bloom post-process effect: clears the base fields, sets the
 * default bloom parameters, names and hashes the effect, then installs the
 * final virtual table.
 */

typedef struct BloomVec {
    float x;                /* 0x20 */
    float y;                /* 0x24 */
    float z;                /* 0x28 */
} BloomVec;

typedef struct AglPostProcBloom {
    unsigned char enabled;  /* 0x0 */
    unsigned char active;   /* 0x1 */
    char pad_02[0x2];
    const char *name;       /* 0x4 */
    unsigned char flag8;    /* 0x8 */
    char pad_09[0x3];
    unsigned int hash;      /* 0xC */
    const void *vtable;     /* 0x10 */
    char pad_14[0xC];
    BloomVec size;          /* 0x20 */
    char pad_2C[0x4];
    float scale;            /* 0x30 */
    unsigned char passes;   /* 0x34 */
} AglPostProcBloom;

extern const char _vt$20AglPostProcBloomBase[];
extern const char _vt$16AglPostProcBloom[];
extern const char D_FE_0012B818[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *str);

static inline void InitPostProc(AglPostProcBloom *self)
{
    self->enabled = 0;
    self->active = 0;
    self->name = 0;
    self->flag8 = 0;
}

static inline void SetVec(BloomVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void InitBloomBase(AglPostProcBloom *self)
{
    InitPostProc(self);
    self->vtable = _vt$20AglPostProcBloomBase;
    SetVec(&self->size, 64.0f, 64.0f, 64.0f);
    self->scale = 3.0f;
    self->passes = 4;
}

AglPostProcBloom *__16AglPostProcBloom(AglPostProcBloom *self)
{
    InitBloomBase(self);
    self->name = D_FE_0012B818;
    self->hash = GenerateHash32__7ApeHashPCc(D_FE_0012B818);
    self->vtable = _vt$16AglPostProcBloom;
    return self;
}
