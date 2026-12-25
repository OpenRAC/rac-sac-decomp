/* FreeAllMotions__19ApeAnimationLibrary -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the motions of the library one by one, always the first of the sorted map.
 */

typedef struct ApeAnimDef ApeAnimDef;

typedef struct DefEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimDef *value;              /* 0x04 */
} DefEntry;

typedef struct DefMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    DefEntry *items;                /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} DefMap;

typedef struct ApeAnimationLibrary {
    unsigned int hash;              /* 0x00 */
    DefMap motions;                 /* 0x04 */
} ApeAnimationLibrary;

extern void Sort__t10ApeTBinMap2ZUiZP10ApeAnimDef(DefMap *self);
extern void FreeMotion__19ApeAnimationLibraryUi(ApeAnimationLibrary *self, unsigned int hash);

static __inline__ void FirstDef(DefMap *self)
{
    self->cursor = 0;
    Sort__t10ApeTBinMap2ZUiZP10ApeAnimDef(self);
}

static __inline__ unsigned char IsDoneDef(const DefMap *self)
{
    return self->cursor >= self->count;
}

static __inline__ unsigned int CurrentDefKey(const DefMap *self)
{
    return self->items[self->cursor].key;
}

void FreeAllMotions__19ApeAnimationLibrary(ApeAnimationLibrary *self)
{
    for (FirstDef(&self->motions); !IsDoneDef(&self->motions); FirstDef(&self->motions)) {
        FreeMotion__19ApeAnimationLibraryUi(self, CurrentDefKey(&self->motions));
    }

}
