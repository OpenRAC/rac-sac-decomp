/* __19AglPostProcMaskBase -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the post-process mask: clears the effect's state and its
 * array, sets the colour to opaque black and names the effect.
 * The name is cleared before it is set and the array's count is cleared a
 * second time at the end: the retail code performs these stores too.
 */
typedef struct {
    void *items;                /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    int unk_08;                 /* 0x08 */
    unsigned short itemSize;    /* 0x0C */
    int unk_10;                 /* 0x10 */
} ApeArray;

typedef struct {
    unsigned char r, g, b, a;
} ApeRGBA;

typedef struct {
    unsigned char unk_00;       /* 0x00 */
    unsigned char unk_01;       /* 0x01 */
    const char *name;           /* 0x04 */
    unsigned char unk_08;       /* 0x08 */
    unsigned int hash;          /* 0x0C */
    const void *vtable;         /* 0x10 */
    ApeArray array;             /* 0x14 */
    unsigned char unk_28;       /* 0x28 */
    ApeRGBA color;              /* 0x29 */
    int unk_30;                 /* 0x30 */
    int unk_34;                 /* 0x34 */
} AglPostProcMaskBase;

extern const char _vt$19AglPostProcMaskBase[];
extern const char D_FE_00129408[];
extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

static __inline__ ApeArray *ConstructArray(ApeArray *array, int itemSize)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->unk_08 = 0;
    array->itemSize = itemSize;
    array->unk_10 = 0;
    return array;
}

static __inline__ void SetName(AglPostProcMaskBase *self, const char *name)
{
    self->name = name;
    self->hash = GenerateHash32__7ApeHashPCc(name);
}

static __inline__ void Clear(ApeArray *array)
{
    array->count = 0;
}

AglPostProcMaskBase *__19AglPostProcMaskBase(AglPostProcMaskBase *self)
{
    self->unk_00 = 0;
    self->unk_01 = 0;
    self->name = 0;
    self->unk_08 = 0;
    self->vtable = _vt$19AglPostProcMaskBase;
    ConstructArray(&self->array, 4);
    self->unk_28 = 0;
    Set__7ApeRGBAUcUcUcUc(&self->color, 0, 0, 0, 0xFF);
    self->unk_30 = 8;
    self->unk_34 = 0;
    SetName(self, D_FE_00129408);
    Clear(&self->array);
    return self;
}
