/* CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby -- 388 bytes. LEVEL1.REL 0x11B100 (20 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3A; 8 of 97 words differ.
 * Control flow matches. In the grid address computation the base address
 * and the pool index swap two temporaries, and the same swap appears in the
 * later node address add. Register allocation mismatch.
 *
 * Retires a crate from its troupe: swap-removes its group entry, clears its
 * entry link, pushes it onto the troupe's free list and sets status bits on
 * its grid node; a crate without a group entry only releases its grid
 * handle.
 *
 * Reopen with the grid address written as a single expression indexing the
 * grid array (instead of taking a pointer into it first), or with the pool
 * byte loaded before the base address, to change which temporary is
 * allocated first; the Pokitaru source it was adapted from may use that
 * form.
 */
typedef struct Entry {
    unsigned short a;
    char pad2;
    unsigned char idx;
    char rest[12];
} Entry;                        /* size 0x10 */

typedef struct Group {
    char pad0[0x14];
    Entry *entries;             /* 0x14 */
    int count;                  /* 0x18 */
    char pad1[4];
} Group;                        /* size 0x20 */

typedef struct Slot {
    unsigned short handle;
    char pad_02;
    unsigned char pool;         /* 0x03 */
} Slot;

typedef struct WorldGrid {
    char pad_00[0x64];
    char *nodes;                /* 0x64 */
} WorldGrid;                    /* size 0x68 */

typedef struct Rec {
    char pad0[0x44];
    unsigned char group;        /* 0x44 */
    char pad1[0x4C - 0x45];
    Entry *entry;               /* 0x4C */
    char pad2[0x58 - 0x50];
    Slot *slot;                 /* 0x58 */
    char pad3[0x6C - 0x5C];
    struct Rec *next;           /* 0x6C */
    char pad4[0x78 - 0x70];
    unsigned char flags;        /* 0x78 */
    char pad5[0x7C - 0x79];
    void *apeObj;               /* 0x7C */
    char pad6[0x80 - 0x80];
} Rec;                          /* size 0x80 */

typedef struct Table {
    char pad0[0xC];
    Rec *recs;                  /* 0x0C */
} Table;

typedef struct Troupe {
    char pad0[4];
    Table *table;               /* 0x04 */
    Group *groups;              /* 0x08 */
    char pad1[0x40 - 0xC];
    Rec *head;                  /* 0x40 */
} Troupe;

extern WorldGrid G_dynaGrid[];
extern void func_L01_11AFC8(Rec *r);
extern int WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int handle);
extern void SetVisible__6ApeObjbT1(void *obj, int a, int b);

void CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(Troupe *t, Rec *r)
{
    Entry *e;
    Entry *last;
    Group *g;
    Rec *recs;
    unsigned char idx;
    unsigned short *w;
    int n;

    e = r->entry;
    if (e == 0) {
        if ((r->flags & 8) == 0) {
            Slot *rel = r->slot;
            WorldGrid *grid = &G_dynaGrid[rel->pool];
            if (rel->handle != 0xFFFF) {
                WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, rel->handle);
                rel->handle = 0xFFFF;
            }
        }
        return;
    }
    recs = t->table->recs;
    g = &t->groups[r->group];
    n = g->count - 1;
    last = g->entries + n;
    g->count = n;
    if (e != last) {
        idx = last->idx;
        *e = *last;
        {
            Rec *q = recs + idx;
            q->entry = e;
        }
    }
    if (r->flags & 2) {
        func_L01_11AFC8(r);
        r->flags = r->flags & 0xF9;
    }
    r->entry = 0;
    {
        Slot *own = r->slot;
        if (own->handle != 0xFFFF) {
            WorldGrid *grid = &G_dynaGrid[own->pool];
            if (grid->nodes != 0) {
                w = (unsigned short *)(grid->nodes + own->handle * 16 + 8);
                *w = *w | 0x28;
            }
        }
    }
    r->flags = r->flags | 8;
    r->next = t->head;
    t->head = r;
    if (r->apeObj != 0) {
        SetVisible__6ApeObjbT1(r->apeObj, 0, 0);
    }
}
