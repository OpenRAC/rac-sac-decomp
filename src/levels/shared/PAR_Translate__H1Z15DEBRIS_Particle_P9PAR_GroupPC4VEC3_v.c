/* PAR_Translate__H1Z15DEBRIS_Particle_P9PAR_GroupPC4VEC3_v -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every debris particle of a group by an offset, batch by batch.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct DEBRIS_Particle {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x30];
} DEBRIS_Particle;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    DEBRIS_Particle *particles;     /* 0x08 */
    unsigned short first;           /* 0x0C */
    unsigned short count;           /* 0x0E */
} PAR_Group;

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void PAR_Translate__H1Z15DEBRIS_Particle_P9PAR_GroupPC4VEC3_v(PAR_Group *group, const VEC3 *offset)
{
    PAR_Group *batch;

    for (batch = group->next; batch != group; batch = batch->next) {
        DEBRIS_Particle *particle = batch->particles + batch->first;
        DEBRIS_Particle *end = particle + batch->count;

        do {
            Add(&particle->pos, offset);
            particle++;
        } while (particle != end);
    }
}
