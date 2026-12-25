/* PAR_TranslateAllSystems__FPC4VEC3 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the particles of every group by an offset, through the translate function of each
 * system that has one. Groups without particles are passed over.
 * The first group's own list is tested once before the loop and again inside it.
 */

typedef struct VEC3 VEC3;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    struct PAR_Group *outerPrevious;        /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
} PAR_Group;

typedef struct PAR_Unit {
    char pad_00[0x10];
    void (*translate)(PAR_Group *group, const VEC3 *offset);        /* 0x10 */
    PAR_Group groups;               /* 0x14 */
    char pad_28[0x4];
} PAR_Unit;

typedef struct PAR_Memory {
    char pad_0000[0x3C];
    PAR_Unit units[256];            /* 0x003C */
    int unitCount;                  /* 0x2C3C */
} PAR_Memory;

extern PAR_Memory D_L01_003223D0;

/* Visits a ring of groups from its head, which is a group too. */
static __inline__ void TranslateRing(PAR_Group *group, void (*translate)(PAR_Group *group, const VEC3 *offset), const VEC3 *offset)
{
    if (group->next != group || group->outerNext != group) {
        PAR_Group *ring = group;

        do {
            PAR_Group *next = group->outerNext;

            if (group->next != group) {
                translate(group, offset);
            }
            group = next;
        } while (group != ring);
    }
}

void PAR_TranslateAllSystems__FPC4VEC3(const VEC3 *offset)
{
    int i;

    for (i = 0; i < D_L01_003223D0.unitCount; i++) {
        PAR_Unit *unit = &D_L01_003223D0.units[i];
        void (*translate)(PAR_Group *group, const VEC3 *offset) = unit->translate;

        if (translate != 0) {
            TranslateRing(&unit->groups, translate, offset);
        }
    }
}
