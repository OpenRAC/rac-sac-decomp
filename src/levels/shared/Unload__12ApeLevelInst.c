/* Unload__12ApeLevelInst -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the level instance's two owned sub-objects through their virtual
 * tables, clearing each slot after release, and then unloads the world the
 * instance holds.
 */

typedef struct VtEntry {
    short delta;
    short index;
    void (*fn)(void *self);
} VtEntry;

typedef struct OwnedObject {
    char pad_00[0xC];
    VtEntry *vtable;          /* 0x0C */
} OwnedObject;

typedef struct ApeLevelInst {
    void *world;              /* 0x00 */
    OwnedObject *first;       /* 0x04 */
    OwnedObject *second;      /* 0x08 */
} ApeLevelInst;

extern void Unload__8ApeWorld(void *world);

void Unload__12ApeLevelInst(ApeLevelInst *self)
{
    if (self->second) {
        self->second->vtable[2].fn((char *)self->second + self->second->vtable[2].delta);
        self->second = 0;
    }
    if (self->first) {
        self->first->vtable[2].fn((char *)self->first + self->first->vtable[2].delta);
        self->first = 0;
    }
    if (self->world) {
        Unload__8ApeWorld(self->world);
        self->world = 0;
    }
}
