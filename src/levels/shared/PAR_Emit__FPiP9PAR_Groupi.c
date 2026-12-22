/* PAR_Emit__FPiP9PAR_Groupi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a particle in a group. A group that was not in the ring of its unit yet joins it
 * with its first particle.
 */

struct Particle;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    struct PAR_Group *outerPrevious;        /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
    char pad_13;
} PAR_Group;

typedef struct PAR_Unit {
    char pad_00[0x14];
    PAR_Group groups;               /* 0x14 */
    char pad_28[4];
} PAR_Unit;

extern PAR_Unit D_L01_0032240C[];
extern struct Particle *func_L01_05FF50(int *emitted, PAR_Group *group, PAR_Unit *unit, int count);

static __inline__ void Link(PAR_Group *group, PAR_Group *ring)
{
    if (group->outerPrevious != ring) {
        group->outerNext = ring;
        group->outerPrevious = ring->outerPrevious;
        ring->outerPrevious->outerNext = group;
        ring->outerPrevious = group;
    }
}

struct Particle *PAR_Emit__FPiP9PAR_Groupi(int *emitted, PAR_Group *group, int count)
{
    PAR_Unit *unit = &D_L01_0032240C[group->unit];
    struct Particle *particle = func_L01_05FF50(emitted, group, unit, count);

    if (group->next != group && group->outerPrevious == group)
        Link(group, &unit->groups);
    return particle;
}
