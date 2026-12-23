/* ReleaseResources__8ApeWorld -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the world's object list from its end: every object is taken out of the
 * list, loses its world flags and is told to release itself.
 */

typedef struct VMethod {
    short delta;
    short index;
    void (*func)(void *self);
} VMethod;

typedef struct ApeBaseObj {
    char pad_00[4];
    unsigned int flags;             /* 0x04 */
    char pad_08[4];
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct ApeObjArray {
    ApeBaseObj **items;             /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
} ApeObjArray;

typedef struct ApeWorld {
    char pad_00[0x40];
    ApeObjArray objects;            /* 0x40 */
} ApeWorld;

extern void Delete__t9ApeTArray1ZP10ApeBaseObji(ApeObjArray *self, int index);

static __inline__ int Count(const ApeObjArray *self)
{
    return self->count;
}

static __inline__ ApeBaseObj **At(ApeObjArray *self, int index)
{
    return &self->items[index];
}

void ReleaseResources__8ApeWorld(ApeWorld *self)
{
    while (Count(&self->objects) != 0) {
        int last = Count(&self->objects) - 1;
        ApeBaseObj *object = *At(&self->objects, last);

        Delete__t9ApeTArray1ZP10ApeBaseObji(&self->objects, last);
        object->flags &= ~0x03C00000;
        object->vtbl[2].func((char *)object + object->vtbl[2].delta);
    }
}
