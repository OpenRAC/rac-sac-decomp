/* Init__14NinjaClimbRoof -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the ninja back from the edge and down below the roof, and keeps that place
 * as the start of the climb.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    int flags;                              /* 0x64 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaClimbRoof {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    VEC3 startPos;                          /* 0x0C */
} NinjaClimbRoof;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Moves a position along the ground by a distance in the given direction. */
static __inline__ void MoveAlong(VEC3 *pos, const VEC3 *direction, float distance)
{
    float x = direction->x * distance;
    float z = direction->z * distance;

    pos->x += x;
    pos->z += z;
}

void Init__14NinjaClimbRoof(NinjaClimbRoof *self)
{
    Moby *moby = self->machine->moby;

    MoveAlong(&moby->pos, &moby->forward, -1.5f);
    moby->pos.y -= 2.62f;
    CopyVec3(&self->startPos, &self->machine->moby->pos);
}
