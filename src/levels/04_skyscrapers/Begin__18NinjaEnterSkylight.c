/* Begin__18NinjaEnterSkylight -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump through the skylight, two units behind the place of the ninja.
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


typedef struct NinjaEnterSkylight {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaEnterSkylight;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

/* Moves a position by a distance in the given direction. */
static __inline__ void MoveAlong(VEC3 *pos, const VEC3 *direction, float distance)
{
    pos->x += direction->x * distance;
    pos->y += direction->y * distance;
    pos->z += direction->z * distance;
}

void Begin__18NinjaEnterSkylight(NinjaEnterSkylight *self)
{
    Moby *moby = self->machine->moby;

    moby->flags |= 0x400;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 9, 0.0f);
    MoveAlong(&moby->pos, &moby->forward, -2.0f);
}
