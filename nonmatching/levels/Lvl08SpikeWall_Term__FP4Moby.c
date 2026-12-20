/* Lvl08SpikeWall_Term__FP4Moby -- 104 bytes. LEVEL23.REL 0x0CB130 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2A; 4 of 26 words differ.
 * Register allocation. Retail loads the kind byte into $a0 and the 0x68
 * grid-entry size into $v1, multiplies, and uses the product in $a0 as the
 * address base. The attempt has those two swapped, with the kind in $v1 and
 * the size in $a0. Everything else, including the troupe calls and the
 * removal call, matches.
 *
 * Termination routine for a spike wall. It destroys the two actor troupes
 * in the object's record, removes the object's entry from the world grid
 * (selected by its kind byte) if the id is valid, and marks the id invalid.
 *
 * Reopen with the grid address computed inline in the removal call
 * (indexing the grid array by the kind field directly) and without the
 * kind, id and slot locals, since those hoisted temporaries probably
 * dictate the allocation order. Also try reading the kind after the id.
 */
/* Lvl08SpikeWall_Term__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the two actor troupes of the object's record, removes its entry
 * from the world grid and marks the id invalid.
 * Adapted from Size Matters src/levels/24_treehouse/LEVEL_24_199B90.c.
 */

typedef struct WorldGrid {
    char pad[0x68];
} WorldGrid;

typedef struct Rec {
    unsigned short id;  /* 0x00 */
    char pad_02;
    unsigned char kind; /* 0x03 */
    char pad_04[4];
    char troupeA[0x28 - 8 + 0x28]; /* 0x08 */
} Rec;

struct Moby {
    unsigned char pad_00[0x58];
    Rec *rec; /* 0x58 */
};

extern WorldGrid G_dynaGrid[];
extern void ACTOR_DestroyTroupe__FP12ACTOR_Troupe(void *);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *, int);

void Lvl08SpikeWall_Term__FP4Moby(struct Moby *self)
{
    Rec *rec;
    WorldGrid *slot;
    unsigned int id;
    int kind;

    rec = self->rec;
    ACTOR_DestroyTroupe__FP12ACTOR_Troupe(&rec->troupeA[0]);
    ACTOR_DestroyTroupe__FP12ACTOR_Troupe(&rec->troupeA[0x28]);
    kind = rec->kind;
    id = rec->id;
    slot = G_dynaGrid + kind;
    if (id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(slot, id);
        rec->id = 0xFFFF;
    }
}
