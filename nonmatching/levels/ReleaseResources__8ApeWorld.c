/* ReleaseResources__8ApeWorld -- 164 bytes. FE.REL 0x0AD928 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 8 of 41 words differ.
 * The compiler keeps the array address in a saved register from the start
 * and emits the saved-register stores in the opposite order. Retail first
 * holds the address in a scratch register and copies it to a saved one
 * later, which also shifts a branch target and an address add. This is
 * register allocation and frame-save ordering.
 *
 * Empties the world's object array from the end: each entry is removed from
 * the array, its flag bits are cleared, and its destructor is called
 * through its descriptor with the object's adjusted base pointer.
 *
 * Reopen with the array address not held in a long-lived local, referring
 * to the array through the world pointer at each use, so the address is
 * only copied into a saved register after the first count test as in
 * retail.
 */
struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct ApeBaseObjDesc {
    char pad_00[0x10];
    short adjust;                       /* 0x10 */
    void (*destroy)(void *);            /* 0x14 */
};

struct ApeBaseObj {
    char pad_00[4];
    unsigned int flags;                 /* 0x04 */
    char pad_08[4];
    struct ApeBaseObjDesc *desc;        /* 0x0C */
};

struct ApeWorld {
    char pad_00[0x40];
    struct ApeArray objs;               /* 0x40 */
};

extern void Delete__t9ApeTArray1ZP10ApeBaseObji(struct ApeArray *self, int index);

void ReleaseResources__8ApeWorld(struct ApeWorld *self)
{
    struct ApeArray *arr;
    struct ApeBaseObj *obj;
    int last;

    arr = &self->objs;
    if (arr->count != 0) {
        do {
            last = arr->count - 1;
            obj = (struct ApeBaseObj *)self->objs.items[last];
            Delete__t9ApeTArray1ZP10ApeBaseObji(arr, last);
            obj->flags &= 0xFC3FFFFF;
            obj->desc->destroy((char *)obj + obj->desc->adjust);
        } while (arr->count != 0);
    }
}
