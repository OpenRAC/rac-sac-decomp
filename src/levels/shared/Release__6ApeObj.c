/* Release__6ApeObj -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Detaches and releases every child of the object, then releases the
 * object itself.
 */

typedef struct ApeObj ApeObj;

typedef struct ApeObjVtbl {
    char pad_00[0x10];
    short release_adjust;                         /* 0x10 */
    void (*release)(void *self);                  /* 0x14 */
    char pad_18[0x30 - 0x18];
    short remove_child_adjust;                    /* 0x30 */
    void (*remove_child)(void *self, ApeObj *child); /* 0x34 */
} ApeObjVtbl;

struct ApeObj {
    char pad_00[0x0C];
    ApeObjVtbl *vtbl;    /* 0x0C */
    char pad_10[0xF8 - 0x10];
    ApeObj *next;        /* 0xF8 */
    ApeObj *first_child; /* 0xFC */
};

extern void Release__10ApeBaseObj(ApeObj *self);

void Release__6ApeObj(ApeObj *self)
{
    ApeObj *next = self->first_child;
    ApeObj *child = next;

    while (next != 0) {
        next = next->next;
        self->vtbl->remove_child((char *)self + self->vtbl->remove_child_adjust, child);
        child->vtbl->release((char *)child + child->vtbl->release_adjust);
        child = next;
    }
    Release__10ApeBaseObj(self);
}
