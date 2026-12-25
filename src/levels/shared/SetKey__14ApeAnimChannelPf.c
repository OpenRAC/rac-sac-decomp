/* SetKey__14ApeAnimChannelPf -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes a new key to the channel's own setter and marks the channel as
 * changed, unless writing is disabled.
 */

typedef struct ApeAnimChannelVTable {
    char pad_00[0x10];
    short setKeyLocalThis;                          /* 0x10 */
    short setKeyLocalIndex;
    void (*setKeyLocal)(void *self, float *key);    /* 0x14 */
} ApeAnimChannelVTable;

typedef struct ApeAnimChannel {
    char pad_00[0xC];
    unsigned char dirty;                            /* 0x0C */
    unsigned char disableWrite;                     /* 0x0D */
    char pad_0E[0x1E];
    const ApeAnimChannelVTable *vtable;             /* 0x2C */
} ApeAnimChannel;

void SetKey__14ApeAnimChannelPf(ApeAnimChannel *self, float *key)
{
    if (!self->disableWrite) {
        self->vtable->setKeyLocal((char *)self + self->vtable->setKeyLocalThis, key);
        self->dirty = 1;
    }
}
