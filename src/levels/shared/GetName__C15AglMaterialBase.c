/* GetName__C15AglMaterialBase -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the name from the material's owner object through its virtual
 * method, or an empty default string when the material has no owner.
 */

typedef struct VtableEntry {
    short delta;
    short index;
    const char *(*func)(void *self);
} VtableEntry;

typedef struct NamedObject {
    char pad_00[0xC];
    VtableEntry *vtable;        /* 0x0C */
} NamedObject;

typedef struct AglMaterialBase {
    char pad_00[0x14];
    NamedObject *owner;         /* 0x14 */
} AglMaterialBase;

extern const char D_FE_001280C8[];

const char *GetName__C15AglMaterialBase(const AglMaterialBase *self)
{
    NamedObject *owner = self->owner;

    if (owner)
        return owner->vtable[3].func((char *)owner + owner->vtable[3].delta);
    return D_FE_001280C8;
}
