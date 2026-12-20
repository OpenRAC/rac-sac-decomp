/* ANIM_GetBoneCount__FPC4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the moby's attached object (through its virtual table) for its
 * skeleton and returns the skeleton's bone count, or 0 when either is missing.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/MOBY_GetBoneCount__FPC4Moby.c, the same routine.
 */

typedef struct Skeleton {
    char pad_00[0x2C];
    unsigned short boneCount; /* 0x2C */
} Skeleton;

typedef struct VtEntry {
    short delta;
    short index;
    Skeleton *(*fn)(void *self);
} VtEntry;

typedef struct Vtable {
    VtEntry entries[8];
} Vtable;

typedef struct Component {
    char pad_00[0xC];
    Vtable *vtable;           /* 0x0C */
} Component;

typedef struct Moby {
    char pad_00[0x4C];
    Component *component;     /* 0x4C */
} Moby;

#define GET_SKELETON(c) \
    ((c)->vtable->entries[7].fn((char *)(c) + (c)->vtable->entries[7].delta))

int ANIM_GetBoneCount__FPC4Moby(const Moby *self)
{
    if (self->component != 0 && GET_SKELETON(self->component) != 0)
        return GET_SKELETON(self->component)->boneCount;
    return 0;
}
