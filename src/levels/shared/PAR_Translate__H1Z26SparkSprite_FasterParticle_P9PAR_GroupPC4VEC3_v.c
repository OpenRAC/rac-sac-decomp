/* PAR_Translate__H1Z26SparkSprite_FasterParticle_P9PAR_GroupPC4VEC3_v -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every particle of a group by an offset, block by block.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PAR_Translate__H1Z13DUST_Particle_P9PAR_GroupPC4VEC3_v.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SparkSprite_FasterParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    char pad_14[0x18];
} SparkSprite_FasterParticle;

/* A block of particles; the list starts and ends on the group itself. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void PAR_Translate__H1Z26SparkSprite_FasterParticle_P9PAR_GroupPC4VEC3_v(PAR_Group *group, const VEC3 *offset)
{
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        SparkSprite_FasterParticle *p = (SparkSprite_FasterParticle *)node->data + node->first;
        SparkSprite_FasterParticle *end = p + node->count;

        do {
            VEC_Add(&p->pos, &p->pos, offset);
            p++;
        } while (p != end);
    }
}
