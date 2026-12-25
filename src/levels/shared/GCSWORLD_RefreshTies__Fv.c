/* GCSWORLD_RefreshTies__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives every tie the default distances at which its detail model fades, so far
 * away that the fade never shows.
 */

typedef struct Tie {
    char pad_00[0x48];
    float fadeStartSq;          /* 0x48 */
    float fadeEndSq;            /* 0x4C */
    float fadeBase;             /* 0x50 */
    float fadeSlope;            /* 0x54 */
    char pad_58[0x18];
} Tie;                          /* 0x70 */

typedef struct GcsWorld {
    char pad_000[0xE4];
    Tie *ties;                  /* 0x0E4 */
    int tieCount;               /* 0x0E8 */
} GcsWorld;

extern GcsWorld g_gcs_world;

void GCSWORLD_RefreshTies__Fv(void)
{
    Tie *tie = g_gcs_world.ties;
    Tie *end = tie + g_gcs_world.tieCount;

    for (; tie != end; tie++) {
        tie->fadeStartSq = 1.0e10f;
        tie->fadeEndSq = 1.00001997e10f;
        tie->fadeBase = 200001.0f;
        tie->fadeSlope = -2.0f;
    }
}
