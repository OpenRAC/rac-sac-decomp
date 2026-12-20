/* Clone__C6ApeTag -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a new tag that owns a copy of this tag's data block, sized to the
 * same byte count, and sets the copy's data through SetData.
 */

typedef struct ApeTag {
    short kind;                  /* 0x00 */
    char pad_02[0x2];
    void *data;                  /* 0x04 */
    unsigned int size;           /* 0x08 */
} ApeTag;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);
extern void SetData__6ApeTagPcUi(ApeTag *self, void *data, unsigned int size);

ApeTag *Clone__C6ApeTag(const ApeTag *self)
{
    void *copy = _Alloc__6ApeMemUi10ApeMemPooli(self->size, 0, 16);
    ApeTag *tag;

    memcpy(copy, self->data, self->size);
    tag = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    tag->kind = 1;
    tag->data = 0;
    tag->size = 0;
    SetData__6ApeTagPcUi(tag, copy, self->size);
    return tag;
}
