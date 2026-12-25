/* _$_8ApeWorld -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the world: deletes its string buffer, gives back its resource
 * number, drops the shared visibility set (PVS) when the world uses it,
 * destroys the member objects and frees the memory when asked to.
 * Both arms of the reference count test release the PVS; only the
 * arm for the last reference also clears the pointer.
 */

typedef struct ApeStringBuffer ApeStringBuffer;

typedef struct ApeCookedBuffers {
    char pad_00[0x30];
} ApeCookedBuffers;

typedef struct ApeArrayBase {
    void *items;                    /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
} ApeArrayBase;

typedef struct ApePVS ApePVS;

typedef struct ApePVSVtable {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;                    /* 0x12 */
    void (*release)(void *self);     /* 0x14 */
} ApePVSVtable;

struct ApePVS {
    short refCount;                 /* 0x0 */
    char pad_02[0xA];
    ApePVSVtable *vtable;           /* 0xC */
};

typedef struct ApeWorld {
    char pad_00[0x40];
    ApeArrayBase objects;           /* 0x40 */
    char pad_48[0xC];
    unsigned char slot;             /* 0x54 */
    char pad_55[0x3];
    ApeStringBuffer *strings;       /* 0x58 */
    unsigned int flags;             /* 0x5C */
    ApeCookedBuffers cookedBuffers; /* 0x60 */
} ApeWorld;

typedef struct ApeWorldGlobals {
    ApeWorld *worlds[8];            /* 0x00 */
    unsigned char worldCount;       /* 0x20 */
    char pad_21[0x3];
    ApePVS *pvs;                    /* 0x24 */
} ApeWorldGlobals;

extern ApeWorldGlobals _8ApeWorld$s_Globals;

extern void _$_15ApeStringBuffer(ApeStringBuffer *self, int flags);
extern void FreeResourceID__8ApeWorldUc(ApeWorld *self, unsigned char id);
extern void _$_16ApeCookedBuffers(ApeCookedBuffers *self, int flags);
extern void Destroy__12ApeArrayBase(ApeArrayBase *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

static __inline__ void Release(ApePVS *pvs)
{
    ApePVSVtable *vtable = pvs->vtable;

    vtable->release((char *)pvs + vtable->delta);
}

void _$_8ApeWorld(ApeWorld *self, int flags)
{
    if (self->strings != 0) {
        _$_15ApeStringBuffer(self->strings, 3);
        self->strings = 0;
    }
    FreeResourceID__8ApeWorldUc(self, self->slot);
    _8ApeWorld$s_Globals.worldCount--;
    if (self->flags & 2) {
        ApePVS *pvs = _8ApeWorld$s_Globals.pvs;

        if (pvs != 0) {
            if (pvs->refCount == 1) {
                Release(pvs);
                _8ApeWorld$s_Globals.pvs = 0;
            } else {
                Release(pvs);
            }
        }
    }
    _$_16ApeCookedBuffers(&self->cookedBuffers, 2);
    Destroy__12ApeArrayBase(&self->objects);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
