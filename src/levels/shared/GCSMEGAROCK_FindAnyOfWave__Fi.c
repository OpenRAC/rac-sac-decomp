/* GCSMEGAROCK_FindAnyOfWave__Fi -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the wave entry for an index (defaults for the first eleven, then a
 * table gated by a record id), then returns the first list item in the
 * global list whose key matches that entry's key.
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105538.c.
 */

struct Item {
    struct Item *next;              /* 0x00 */
    char pad04[0x5A0];
    int key;                        /* 0x5A4 */
};

struct Head {
    struct Item *first;             /* 0x00 */
};

struct Node {
    struct Node *next;              /* 0x00 */
    char pad04[8];
    struct Head *head;              /* 0x0C */
};

struct Entry {
    char pad00[0x2C];
    int key;                        /* 0x2C */
    char pad30[0x6C];
};

struct Rec {
    int id;
    char pad04[8];
};

struct Big {
    char pad[0x4103C];
    struct Rec rec[1];
};

extern struct Entry g_gcs_waveDefaults[];
extern struct Entry D_L24_00378EB0[];
extern struct Big g_gcs;
extern struct Node *D_L24_003A4A80;

struct Item *GCSMEGAROCK_FindAnyOfWave__Fi(int idx)
{
    struct Entry *e;
    struct Node *n;
    struct Item *it;
    int key;

    if (idx < 0) {
        e = 0;
    } else if (idx < 11) {
        e = &g_gcs_waveDefaults[idx];
    } else {
        idx -= 11;
        if (g_gcs.rec[idx].id == -1) {
            e = 0;
        } else {
            e = &D_L24_00378EB0[idx];
        }
    }
    if (e == 0) {
        return 0;
    }
    key = e->key;
    for (n = D_L24_003A4A80; n != 0; n = n->next) {
        for (it = n->head->first; it != 0; it = it->next) {
            if (it->key == key) {
                return it;
            }
        }
    }
    return 0;
}
