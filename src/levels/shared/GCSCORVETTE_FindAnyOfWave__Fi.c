/* GCSCORVETTE_FindAnyOfWave__Fi -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the list item whose key matches the key of a wave entry.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105538.c.
 */

struct Item {
    struct Item *next_00;
    char pad_04[0x42C];
    int key_430;
};

struct Head {
    struct Item *first_00;
};

struct Node {
    struct Node *next_00;
    char pad_04[8];
    struct Head *head_0C;
};

struct Wave {
    char pad_00[0x2C];
    int key_2C;
    char pad_30[0x6C];
};

struct Rec {
    int id;
    char pad_04[8];
};

struct GcsBig {
    char pad_00[0x4103C];
    struct Rec rec[1];
};

extern struct Wave g_gcs_waveDefaults[];
extern struct Wave D_L24_00378EB0[];
extern struct GcsBig g_gcs;
extern struct Node *D_L24_003A43B8;

struct Item *GCSCORVETTE_FindAnyOfWave__Fi(int idx)
{
    struct Wave *w;
    struct Node *n;
    struct Item *it;
    int key;

    if (idx < 0) {
        w = 0;
    } else if (idx < 11) {
        w = &g_gcs_waveDefaults[idx];
    } else {
        idx -= 11;
        if (g_gcs.rec[idx].id == -1) {
            w = 0;
        } else {
            w = &D_L24_00378EB0[idx];
        }
    }
    if (w == 0) {
        return 0;
    }
    key = w->key_2C;
    for (n = D_L24_003A43B8; n != 0; n = n->next_00) {
        for (it = n->head_0C->first_00; it != 0; it = it->next_00) {
            if (it->key_430 == key) {
                return it;
            }
        }
    }
    return 0;
}
