/* Init__10NinjaReset -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the ninja starts and which way it faces, on the ground plane.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct VEC2 {
    float x;                                /* 0x00 */
    float z;                                /* 0x04 */
} VEC2;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                             /* 0x0C */
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct NinjaReset {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    VEC2 start;                             /* 0x0C */
    VEC2 facing;                            /* 0x14 */
} NinjaReset;

static __inline__ void Flatten(VEC2 *out, const VEC4 *v)
{
    out->x = v->x;
    out->z = v->z;
}

void Init__10NinjaReset(NinjaReset *self)
{
    Flatten(&self->start, &self->machine->actor->matrix.row[3]);
    Flatten(&self->facing, &self->machine->actor->matrix.row[2]);
}
