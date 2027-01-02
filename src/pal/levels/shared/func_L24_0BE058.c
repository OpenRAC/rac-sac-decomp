/* func_L24_0BE058 -- 556 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves every actor of the troupe and advances its animation; an actor whose
 * life is over is destroyed and replaced by the last one of its group.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX43 {
    VEC3 axis[3];                   /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct LWANIM_Context {
    char pad_00[0x54];
} LWANIM_Context;

typedef struct LWANIM_Accumulator {
    int state;
} LWANIM_Accumulator;

typedef struct Actor {
    MATRIX43 matrix;                /* 0x00 */
    VEC3 velocity;                  /* 0x30 */
    float time;                     /* 0x3C */
    float rate;                     /* 0x40 */
    LWANIM_Context context;         /* 0x44 */
} Actor;

typedef struct Group {
    struct Group *next;             /* 0x00 */
    char pad_04[8];
    Actor *actors;                  /* 0x0C */
    int count;                      /* 0x10 */
} Group;

typedef struct LWANIM_Table {
    void *states;                   /* 0x00 */
    int count;                      /* 0x04 */
} LWANIM_Table;

typedef struct Troupe {
    char pad_00[8];
    Group *groups;                  /* 0x08 */
    char pad_0C[0x1C];
    LWANIM_Table table;             /* 0x28 */
    LWANIM_Accumulator accumulator; /* 0x30 */
} Troupe;

extern void func_L24_0BE038(Actor *actor);
extern void LWANIM_AccumulatorUpdateBegin__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);
extern void LWANIM_AccumulatorUpdateContext__FP18LWANIM_AccumulatorP12LWANIM_TableP14LWANIM_Context(
    LWANIM_Accumulator *accumulator, LWANIM_Table *table, LWANIM_Context *context);
extern void LWANIM_AccumulatorUpdateEnd__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);

void func_L24_0BE058(Troupe *self)
{
    Group *group;

    LWANIM_AccumulatorUpdateBegin__FP18LWANIM_Accumulator(&self->accumulator);
    for (group = self->groups; group != 0; group = group->next) {
        Actor *actor = group->actors;
        Actor *end = actor + group->count;

        do {
            if (actor->time * actor->rate > 1.0f) {
                func_L24_0BE038(actor);
                end--;
                if (actor == end)
                    break;
                *actor = *end;
            } else {
                actor->time += 1.0f / 25.0f;
                actor->matrix.pos.x += actor->velocity.x * (1.0f / 25.0f);
                actor->matrix.pos.y += actor->velocity.y * (1.0f / 25.0f);
                actor->matrix.pos.z += actor->velocity.z * (1.0f / 25.0f);
                LWANIM_AccumulatorUpdateContext__FP18LWANIM_AccumulatorP12LWANIM_TableP14LWANIM_Context(
                    &self->accumulator, &self->table, &actor->context);
                actor++;
            }
        } while (actor != end);
        group->count = end - group->actors;
    }
    LWANIM_AccumulatorUpdateEnd__FP18LWANIM_Accumulator(&self->accumulator);
}
