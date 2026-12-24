/* __11ApeInstance15ApeEBaseObjType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an instance: builds the object base, installs the virtual table, sets
 * a default flag and resets the rest.
 */

typedef struct ApeInstance {
    unsigned char pad_00[0xC];
    const void *vtable;                     /* 0x0C */
    unsigned char pad_10[0x120];
    unsigned long long flags;               /* 0x130 */
} ApeInstance;

extern const unsigned char _vt$11ApeInstance[];
extern ApeInstance *__6ApeObj15ApeEBaseObjType(ApeInstance *self, int type);
extern void Reset__11ApeInstance(ApeInstance *self);

ApeInstance *__11ApeInstance15ApeEBaseObjType(ApeInstance *self, int type)
{
    __6ApeObj15ApeEBaseObjType(self, type);
    self->vtable = _vt$11ApeInstance;
    self->flags |= 1ULL << 51;
    Reset__11ApeInstance(self);
    return self;
}
