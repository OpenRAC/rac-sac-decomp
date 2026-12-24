/* PAR_RegisterSystem__FPC10PAR_System -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of the particle system with this description, registering it
 * when the table does not hold it yet.
 * Ported from OpenRAC/rac5-sm-decomp src/boot/PAR_RegisterSystem__FPC10PAR_System.c.
 */

typedef struct {
    unsigned int descriptor[5];
} PAR_System;

typedef struct {
    PAR_System system; /* 0x00 */
    char pad_14[0x18]; /* 0x14 */
} PAR_Entry;           /* 0x2C */

typedef struct {
    PAR_Entry entries[256]; /* 0x0000 */
    int count;              /* 0x2C00 */
} PAR_Table;

extern PAR_Table D_L01_0032240C;
extern int func_L01_05F600(const PAR_System *system, int reuse);

int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system)
{
    PAR_Entry *entry = D_L01_0032240C.entries;
    PAR_Entry *end = entry + D_L01_0032240C.count;
    int index;

    for (; entry != end; ++entry) {
        if (system->descriptor[0] == entry->system.descriptor[0] &&
            system->descriptor[1] == entry->system.descriptor[1] &&
            system->descriptor[2] == entry->system.descriptor[2] &&
            system->descriptor[3] == entry->system.descriptor[3] &&
            system->descriptor[4] == entry->system.descriptor[4]) {
            break;
        }
    }
    index = entry - D_L01_0032240C.entries;
    if (index == D_L01_0032240C.count) {
        return func_L01_05F600(system, 0);
    }
    return index;
}
