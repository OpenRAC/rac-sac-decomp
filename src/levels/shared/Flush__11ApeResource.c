/* Flush__11ApeResource -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deletes the objects of the resource singleton from the last one, until an
 * empty entry is found.
 */

typedef struct ApeBaseObj ApeBaseObj;

typedef struct ApeTArray {
    ApeBaseObj **items;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ApeTArray;

extern ApeTArray *GetSingleton__11ApeResource(void);
extern void Delete__t9ApeTArray1ZP10ApeBaseObji(ApeTArray *self, int index);

static __inline__ ApeBaseObj **At(ApeTArray *self, int i)
{
    return &self->items[i];
}

void Flush__11ApeResource(void)
{
    ApeTArray *objects = GetSingleton__11ApeResource();

    while (*At(objects, objects->count - 1)) {
        Delete__t9ApeTArray1ZP10ApeBaseObji(objects, objects->count - 1);
    }
}
