/* PAR_HackRegisterSystemPostInit__FPC10PAR_System -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the registered particle system whose first four words equal those of
 * the given one, and registers it when there is none. The search starts at the
 * last hit and looks at as many entries as are registered, so it can run past
 * the last one, as the retail code does; then it goes backward from the entry
 * before the last hit. The index becomes the new last hit, unless
 * the registration failed with -1, and is returned.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/ENGINE/par/LEVEL_01_096C60.c.
 */

typedef struct PAR_System {
    int words[11]; /* 0x00 */
} PAR_System;

typedef struct SystemTable {
    PAR_System systems[256]; /* 0x0000 */
    int count;               /* 0x2C00 */
} SystemTable;

typedef struct Manager {
    char pad_0000[0x3C];
    SystemTable table; /* 0x003C */
} Manager;

extern int D_L01_00255074;
extern Manager D_L01_003223D0;
extern SystemTable D_L01_0032240C;

extern int func_L01_05F600(const PAR_System *key, int recycle);

static __inline__ int FindSystem(const PAR_System *key, int cursor)
{
    PAR_System *system = &D_L01_0032240C.systems[cursor];
    PAR_System *end = system + D_L01_0032240C.count;

    for (; system != end; ++system) {
        if (key->words[0] == system->words[0] && key->words[1] == system->words[1] && key->words[2] == system->words[2]
            && key->words[3] == system->words[3]) {
            return system - D_L01_0032240C.systems;
        }
    }
    end = &D_L01_0032240C.systems[-1];
    system = &end[cursor];
    for (; system != end; --system) {
        if (key->words[0] == system->words[0] && key->words[1] == system->words[1] && key->words[2] == system->words[2]
            && key->words[3] == system->words[3]) {
            return system - D_L01_0032240C.systems;
        }
    }
    return D_L01_003223D0.table.count;
}

int PAR_HackRegisterSystemPostInit__FPC10PAR_System(const PAR_System *key)
{
    int index = FindSystem(key, D_L01_00255074);
    int created;

    if (index != D_L01_003223D0.table.count) {
        D_L01_00255074 = index;
        return index;
    }
    created = func_L01_05F600(key, 1);
    if (created != -1) {
        D_L01_00255074 = created;
    }
    return created;
}
