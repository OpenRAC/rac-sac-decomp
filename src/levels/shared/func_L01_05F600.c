/* func_L01_05F600 -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a particle unit from its description and returns its index, or -1. When the
 * table is full, a unit that may be replaced and has no particles left gives up its slot.
 */

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    struct PAR_Group *outerPrevious; /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
    unsigned char lastSlot;         /* 0x13 */
} PAR_Group;

typedef struct PAR_UnitDef {
    int key;                        /* 0x00 */
    int unk_04;                     /* 0x04 */
    unsigned short size;            /* 0x08 */
    unsigned char flags;            /* 0x0A, bit 0: may be replaced */
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
} PAR_UnitDef;

typedef struct PAR_Unit {
    PAR_UnitDef def;                /* 0x00 */
    PAR_Group group;                /* 0x14 */
    unsigned short unk_28;          /* 0x28 */
    unsigned short unk_2A;          /* 0x2A */
} PAR_Unit;

typedef struct PAR_State {
    char pad_00[0x3C];
    PAR_Unit units[256];            /* 0x003C */
    int unitCount;                  /* 0x2C3C */
    unsigned short sorted[256];     /* 0x2C40 */
    unsigned short listed[256];     /* 0x2E40 */
    int listedCount;                /* 0x3040 */
    char pad_3044[4];
    unsigned char ready;            /* 0x3048 */
    unsigned char unsorted;         /* 0x3049 */
} PAR_State;

extern PAR_State D_L01_003223D0;

/* A truth value of one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

static __inline__ unsigned char IsEmpty(const PAR_Unit *unit)
{
    const PAR_Group *group = unit->group.outerNext;
    Bool8 empty;

    empty.value = 0;
    if (group == &unit->group)
        empty.value = group->next == group;
    return empty.value;
}

static __inline__ void InitGroup(PAR_Unit *self, int unit, int kind, int lastSlot)
{
    self->unk_2A = 0;
    self->group.outerPrevious = &self->group;
    self->group.outerNext = &self->group;
    self->group.unit = unit;
    self->group.kind = kind;
    self->group.next = &self->group;
    self->group.previous = &self->group;
    self->group.lastSlot = lastSlot;
    self->unk_28 = 0;
}

int func_L01_05F600(const PAR_UnitDef *def, int replace)
{
    int index = D_L01_003223D0.unitCount;
    PAR_Unit *unit = &D_L01_003223D0.units[index];
    int slots = 0x1000 / def->size;

    if (index >= 256) {
        PAR_Unit *it;

        if (replace) {
            for (it = unit - 1;; it--) {
                if (it == D_L01_003223D0.units)
                    return -1;
                if ((it->def.flags & 1) && IsEmpty(it))
                    break;
            }
            unit = it;
            index = unit - D_L01_003223D0.units;
        } else {
            return -1;
        }
    } else {
        D_L01_003223D0.unitCount = index + 1;
    }
    unit->def = *def;
    InitGroup(unit, index, 0, slots - 1);
    D_L01_003223D0.unsorted = 1;
    if (def->unk_0C != 0) {
        D_L01_003223D0.listed[D_L01_003223D0.listedCount] = index;
        D_L01_003223D0.listedCount++;
    }
    return index;
}
