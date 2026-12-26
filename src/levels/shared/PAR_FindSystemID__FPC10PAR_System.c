/* PAR_FindSystemID__FPC10PAR_System -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a registered particle system with the same first five words as the
 * given one. Returns its index, or -1 when there is none.
 */

typedef struct PAR_System {
    int words[11]; /* 0x00 */
} PAR_System;

typedef struct SystemTable {
    PAR_System systems[256]; /* 0x0000 */
    int count;               /* 0x2C00 */
} SystemTable;

extern SystemTable D_L01_0032240C;

int PAR_FindSystemID__FPC10PAR_System(const PAR_System *key)
{
    PAR_System *system = D_L01_0032240C.systems;
    PAR_System *end = system + D_L01_0032240C.count;

    for (;; ++system) {
        if (system == end)
            return -1;
        if (key->words[0] == system->words[0] && key->words[1] == system->words[1] && key->words[2] == system->words[2]
            && key->words[3] == system->words[3] && key->words[4] == system->words[4]) {
            return system - D_L01_0032240C.systems;
        }
    }
}
