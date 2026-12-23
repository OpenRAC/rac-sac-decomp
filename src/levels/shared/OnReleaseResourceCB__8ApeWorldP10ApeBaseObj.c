/* OnReleaseResourceCB__8ApeWorldP10ApeBaseObj -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Release callback of a resource: finds the world that owns it and removes the
 * object from the world's object list.
 */

typedef struct ApeBaseObj {
    short refCount;             /* 0x0 */
    unsigned int flags;         /* 0x4 */
} ApeBaseObj;

typedef struct ApeTArray {
    ApeBaseObj **items;         /* 0x0 */
    unsigned short count;       /* 0x4 */
    unsigned short capacity;    /* 0x6 */
} ApeTArray;

typedef struct ApeWorld {
    char pad_00[0x40];
    ApeTArray objects;          /* 0x40 */
} ApeWorld;

extern ApeWorld *GetFromResourceID__8ApeWorldUc(unsigned char id);
extern void Delete__t9ApeTArray1ZP10ApeBaseObji(ApeTArray *self, int index);
extern void Printf__6ApeLogPCce(const char *format, ...);

extern char D_FE_00248678;
extern const char D_FE_00133E28[];
extern const char D_FE_00133E48[];
extern const char D_FE_00133E80[];
extern const char D_FE_00133EB8[];

static __inline__ int Count(const ApeTArray *self)
{
    return self->count;
}

static __inline__ ApeBaseObj **At(ApeTArray *self, int i)
{
    return &self->items[i];
}

void OnReleaseResourceCB__8ApeWorldP10ApeBaseObj(ApeBaseObj *object)
{
    ApeWorld *world = GetFromResourceID__8ApeWorldUc((object->flags >> 22) & 0xF);
    int i;

    if (!D_FE_00248678) {
        D_FE_00248678 = 1;
        Printf__6ApeLogPCce(D_FE_00133E28, D_FE_00133E48, 276, D_FE_00133E80, D_FE_00133EB8);
    }
    i = Count(&world->objects);
    while (--i != -1) {
        if (object == *At(&world->objects, i)) {
            Delete__t9ApeTArray1ZP10ApeBaseObji(&world->objects, i);
            return;
        }
    }
}
