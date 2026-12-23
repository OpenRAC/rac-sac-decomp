/* Release__6ApeTag -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference from a tag. When the count is no longer positive the
 * tag's data block and the tag itself are freed.
 */

typedef struct ApeTag {
    unsigned short refs;         /* 0x00 */
    char pad_02[0x2];
    void *data;                  /* 0x04 */
    unsigned int size;           /* 0x08 */
} ApeTag;

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

/* Frees a tag and its data, if there is a tag. */
static __inline__ void DeleteTag(ApeTag *self)
{
    if (self != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->data, 0);
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}

void Release__6ApeTag(ApeTag *self)
{
    if ((short)--self->refs <= 0)
        DeleteTag(self);
}
