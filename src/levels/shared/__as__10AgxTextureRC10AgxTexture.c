/* __as__10AgxTextureRC10AgxTexture -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Assignment of a texture record: copies everything and marks the image data
 * of the copy as shared, so that only the original owns it.
 */

typedef struct AgxTextureEntry {
    unsigned int data;              /* 0x00 */
    unsigned short size;            /* 0x04 */
    unsigned short blocks;          /* 0x06 */
    unsigned short width;           /* 0x08 */
    unsigned short height;          /* 0x0A */
    unsigned int pitch : 16;        /* 0x0C */
    unsigned int field_0E : 8;      /* 0x0E */
    unsigned int format : 7;        /* 0x0F */
    unsigned int shared : 1;
} AgxTextureEntry;

typedef struct AgxTexture {
    unsigned long long field_00;    /* 0x00 */
    unsigned long long field_08;    /* 0x08 */
    unsigned long long field_10;    /* 0x10 */
    unsigned long long field_18;    /* 0x18 */
    AgxTextureEntry entries[5];     /* 0x20 */
    unsigned short field_70;        /* 0x70 */
    unsigned short field_72;        /* 0x72 */
    unsigned char field_74;         /* 0x74 */
    unsigned char field_75;         /* 0x75 */
    unsigned char field_76;         /* 0x76 */
    unsigned char field_77;         /* 0x77 */
} AgxTexture;

/* Copies one image record; the copy does not own the data. */
static __inline__ void CopyEntry(AgxTextureEntry *self, const AgxTextureEntry *other)
{
    self->data = other->data;
    self->size = other->size;
    self->blocks = other->blocks;
    self->width = other->width;
    self->height = other->height;
    self->pitch = other->pitch;
    self->field_0E = other->field_0E;
    self->format = other->format;
    self->shared = 1;
}

AgxTexture *__as__10AgxTextureRC10AgxTexture(AgxTexture *self, const AgxTexture *other)
{
    unsigned int i;

    self->field_00 = other->field_00;
    self->field_08 = other->field_08;
    self->field_10 = other->field_10;
    self->field_18 = other->field_18;
    for (i = 0; i < 5; i++) {
        CopyEntry(&self->entries[i], &other->entries[i]);
    }
    self->field_70 = other->field_70;
    self->field_72 = other->field_72;
    self->field_74 = other->field_74;
    self->field_75 = other->field_75;
    self->field_76 = other->field_76;
    self->field_77 = other->field_77;
    return self;
}
