/* _$_10ApeGeomDef -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the geometry definition: releases each attached object
 * through its virtual destructor, then tears down the skeleton reference
 * and the base definition.
 */

struct ApeGeomObjVtbl {
    char pad_00[0x10];
    short adj;                       /* +0x10 */
    char pad_12[2];
    void (*fn)(void *self); /* +0x14 */
};

struct ApeGeomObj {
    char pad_00[0xC];
    struct ApeGeomObjVtbl *vtbl;     /* +0x0C */
};

struct ApeGeomEntry {
    struct ApeGeomObj *obj;          /* +0x00 */
    char pad_04[4];
};

struct ApeGeomDef {
    char pad_00[0xC];
    void *vtbl;                      /* +0x0C */
    char pad_10[0x60];
    unsigned char count;             /* +0x70 */
    char pad_71[0xB];
    struct ApeGeomEntry entries[4];  /* +0x7C */
    char skeleton[4];                /* 0x9C */
};

extern char _vt$10ApeGeomDef[];
extern void *__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(void *ref, void *value);
extern void _$_t10ApeTRefPtr1Z14ApeSkeletonDef(void *ref, int in_charge);
extern void _$_11ApeIDefBase(void *self, int in_charge);

void _$_10ApeGeomDef(struct ApeGeomDef *self, int in_charge)
{
    unsigned int i;

    self->vtbl = _vt$10ApeGeomDef;
    for (i = 0; i < self->count; i++) {
        struct ApeGeomObj *obj = self->entries[i].obj;

        if (obj != 0) {
            obj->vtbl->fn((char *)obj + obj->vtbl->adj);
            self->entries[i].obj = 0;
        }
    }
    __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(self->skeleton, 0);
    _$_t10ApeTRefPtr1Z14ApeSkeletonDef(self->skeleton, 2);
    _$_11ApeIDefBase(self, in_charge);
}

