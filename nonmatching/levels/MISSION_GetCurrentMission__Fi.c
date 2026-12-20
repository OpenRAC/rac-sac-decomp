/* MISSION_GetCurrentMission__Fi -- 216 bytes. LEVEL1.REL 0x0291F0 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x52; 5 of 54 words differ.
 * The loop is close but not identical. Retail adds the entry address with
 * the offset as the first operand, while the attempt reverses the operands,
 * which moves a temporary to a different register. The kind-1 test uses xor
 * against a register holding the constant in retail and an immediate xor in
 * the attempt, and the loop pointer bookkeeping uses a different step
 * constant. Operand order and register allocation.
 *
 * Scans the mission entries of one level group (fixed-size records) and
 * returns the active one. It prefers the highest-priority kind-2 entry,
 * then a kind-1 entry, then a kind-3 entry. Only entries whose flag byte is
 * 1 are considered.
 *
 * Reopen with the entry address built by adding the byte offset to the
 * table pointer through a char pointer cast, and with the kind read once
 * into a local before the if chain so the constant 1 stays in a register
 * for the final comparison.
 */
struct MissionEnt {
    unsigned char flag;     /* 0x00 */
    char pad1[11];
    int kind;               /* 0x0C */
    int prio;               /* 0x10 */
    char pad2[0x48];        /* stride 0x60 */
};

struct MissionGroup {
    struct MissionEnt *table;   /* 0x00 */
    unsigned int count;         /* 0x04 */
};

extern struct MissionGroup g_MISSION_LEVEL_LIST[];

struct MissionEnt *MISSION_GetCurrentMission__Fi(int g)
{
    struct MissionEnt *best = 0;
    struct MissionEnt *three = 0;
    struct MissionEnt *one = 0;
    unsigned int i;

    for (i = 0; i < g_MISSION_LEVEL_LIST[g].count; i++) {
        struct MissionEnt *e = &g_MISSION_LEVEL_LIST[g].table[i];

        if (e->flag == 1) {
            if (e->kind == 2) {
                if (best == 0 || e->prio > best->prio) {
                    best = e;
                }
            } else if (e->kind == 3) {
                three = e;
            } else if (e->kind == 1) {
                one = e;
            }
        }
    }
    if (best) {
        return best;
    }
    return one ? one : three;
}
