/* RIBBON_TranslateInternal__H1Z18RIBBON_LinearGroup_PX01PC4VEC3_v -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every joint of a ribbon by an offset, block by block.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PAR_Translate__H1Z13DUST_Particle_P9PAR_GroupPC4VEC3_v.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RIBBON_LinearJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    char pad_10[0x14];
} RIBBON_LinearJoint;

/* A block of joints; the list starts and ends on the group itself. */
typedef struct RIBBON_LinearGroup {
    struct RIBBON_LinearGroup *previous;    /* 0x00 */
    struct RIBBON_LinearGroup *next;        /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} RIBBON_LinearGroup;

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void RIBBON_TranslateInternal__H1Z18RIBBON_LinearGroup_PX01PC4VEC3_v(RIBBON_LinearGroup *group, const VEC3 *offset)
{
    RIBBON_LinearGroup *node;

    for (node = group->next; node != group; node = node->next) {
        RIBBON_LinearJoint *joint = (RIBBON_LinearJoint *)node->data + node->first;
        RIBBON_LinearJoint *end = joint + node->count;

        do {
            VEC_Add(&joint->position, &joint->position, offset);
            joint++;
        } while (joint != end);
    }
}
