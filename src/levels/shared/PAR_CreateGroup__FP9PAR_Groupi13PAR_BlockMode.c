/* PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an empty particle group for a system, unless the group already exists. The group
 * notes the last particle index of one of its blocks, whose size depends on the block mode.
 */

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    struct PAR_Group *outerPrevious;        /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
    unsigned char lastIndex;        /* 0x13 */
} PAR_Group;

typedef struct PAR_Unit {
    char pad_00[0x8];
    unsigned short particleSize;    /* 0x08 */
    char pad_0A[0x22];
} PAR_Unit;

extern PAR_Unit D_L01_0032240C[];
extern const int D_L01_0029C968[];

extern int func_L01_05FEB8(PAR_Group *group);

void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(PAR_Group *group, int unit, int mode)
{
    if (!func_L01_05FEB8(group)) {
        const PAR_Unit *system = &D_L01_0032240C[unit];

        group->unit = unit;
        group->previous = group;
        group->next = group;
        group->outerPrevious = group;
        group->outerNext = group;
        group->kind = mode;
        group->lastIndex = D_L01_0029C968[mode] / system->particleSize - 1;
    }
}
