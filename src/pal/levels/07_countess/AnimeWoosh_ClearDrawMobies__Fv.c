/* AnimeWoosh_ClearDrawMobies__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Empties the list of mobies drawn during the woosh effect, here and in the
 * draw manager.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags; /* 0x64 */
} Moby;

typedef struct DrawObjManager {
    char pad_00000[0x2CB24];
    Moby *wooshMobies[4]; /* 0x2CB24 */
    int field_2C434;      /* 0x2CB34 */
} DrawObjManager;

typedef struct {
    DrawObjManager *instance;
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern Moby *D_L07_003A0830[4];     /* mobies to draw */
extern unsigned int D_L07_0025C554; /* next free entry */
extern unsigned int D_L07_0025C558; /* number of entries in use */

void AnimeWoosh_ClearDrawMobies__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (D_L07_003A0830[i] != 0) {
            D_L07_003A0830[i]->flags &= ~0x20;
            D_L07_003A0830[i]->flags &= ~0x40000;
            D_L07_003A0830[i] = 0;
            _14DrawObjManager$s_singletonInstance.instance->wooshMobies[i] = 0;
        }
    }
    D_L07_0025C554 = 0;
    D_L07_0025C558 = 0;
}
