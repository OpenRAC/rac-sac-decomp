/* Update__18NinjaEnterSkylightf -- 152 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the ninja two units forward over the first 26 animation frames of his jump through the
 * skylight.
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

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

/* Moves a position by a distance in the given direction. */
static __inline__ void MoveAlong(VEC3 *pos, const VEC3 *direction, float distance)
{
    pos->x += direction->x * distance;
    pos->y += direction->y * distance;
    pos->z += direction->z * distance;
}

void Update__18NinjaEnterSkylightf(NinjaEnterSkylight *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (MOBY_GetMobyAnimTime__FPC4Moby(moby) < 26.0f / 30.0f) {
        MoveAlong(&moby->pos, &moby->forward, 2.0f / (26.0f / 30.0f) * (1.0f / 25.0f));
    }
}
