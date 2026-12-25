/* OperaAlienVerse_GetAvoids__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the list of places that enemies avoid during the alien verse, or none while
 * the verse does not exist.
 */

typedef struct Avoids Avoids;

typedef struct AlienVerseParams {
    char pad_00[0xC];
    Avoids *avoids;                 /* 0x0C */
} AlienVerseParams;

typedef struct Moby {
    char pad_00[0x54];
    AlienVerseParams *params;       /* 0x54 */
} Moby;

extern Moby *D_L18_002141D0;

Avoids *OperaAlienVerse_GetAvoids__Fv(void)
{
    if (D_L18_002141D0 != 0)
        return D_L18_002141D0->params->avoids;
    return 0;
}
