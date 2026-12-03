/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/10_quodrona/LEVEL_10_02B9E8.c
 */

/* LEVEL_10:0x02B9E8 -- for a state 2 object whose record has the known tag, returns the address of the record's entry in the slot table, else 0. */
typedef struct Rec {
    char pad00[0x40];
    char *tag;
    unsigned char kind;
    char pad45[1];
    unsigned short index;
} Rec;

typedef struct Obj {
    char pad00[2];
    unsigned char state;
    char pad03[1];
    Rec *rec;
} Obj;

typedef struct Slot {
    char pad00[0x10];
    char *entries;
    char pad14[4];
} Slot;

typedef struct Reg {
    char pad00[0x24];
    Slot *slots;
} Reg;

typedef struct KindMap {
    char pad00[8];
    unsigned char kind_slot[256];
} KindMap;

extern char D_L01_253FD8[];
extern KindMap D_L01_31B4D8;
extern Reg *D_L01_27DE5C;

char *BREAKABLE_GetFromGridLink__FPC24WorldGridIntersectResult(Obj *o)
{
    Rec *rec;
    Slot *slot;
    int kind;

    if (o->state != 2) {
        return 0;
    }
    rec = o->rec;
    if (rec->tag != D_L01_253FD8) {
        return 0;
    }
    kind = rec->kind;
    slot = &D_L01_27DE5C->slots[D_L01_31B4D8.kind_slot[kind]];
    return slot->entries + rec->index * 4;
}
