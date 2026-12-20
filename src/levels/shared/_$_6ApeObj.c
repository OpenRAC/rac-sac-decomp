/* _$_6ApeObj -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: restores the class virtual table, removes the object from the
 * dirty list and its parent links, runs the owner's virtual cleanup hook, then
 * runs the base object destructor.
 */

struct ApeObjVTabEntry {
    char pad_00[0x30];
    short this_delta;                          /* 0x30 */
    void (*fn)(void *self, void *arg);         /* 0x34 */
};

struct ApeObjIface {
    char pad_00[0xC];
    const struct ApeObjVTabEntry *vtable;      /* 0x0C */
};

struct ApeObj {
    char pad_00[0xC];
    const void *vtable;                        /* 0x0C */
    char pad_10[0xE0];
    struct ApeObjIface *owner;                 /* 0xF0 */
    char pad_F4[0x8];
    struct ApeObj *child;                      /* 0xFC */
};

extern char _vt$6ApeObj[];

extern void RemoveFromDirtyList__6ApeObj(struct ApeObj *self);
extern void SetDef__6ApeObjP11ApeIDefBase(struct ApeObj *self, void *def);
extern void RemoveChild__6ApeObjR6ApeObj(struct ApeObj *self, struct ApeObj *child);
extern void _$_10ApeBaseObj(struct ApeObj *self, int in_charge);

void _$_6ApeObj(struct ApeObj *self, int in_charge)
{
    struct ApeObjIface *owner;

    self->vtable = _vt$6ApeObj;
    RemoveFromDirtyList__6ApeObj(self);
    SetDef__6ApeObjP11ApeIDefBase(self, 0);
    owner = (struct ApeObjIface *)self->owner;
    if (owner != 0) {
        owner->vtable->fn((char *)owner + owner->vtable->this_delta, self);
    }
    if (self->child != 0) {
        RemoveChild__6ApeObjR6ApeObj(self, self->child);
    }
    _$_10ApeBaseObj(self, in_charge);
}
