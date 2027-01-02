/* FlameWall_Move__FP4Mobyb -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the wall forward, lets its flames grow and its arc widen with the time,
 * places the flames and, when asked to, tests what they hit.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct FlameCard {
    VEC3 pos;                               /* 0x00 */
    float size;                             /* 0x0C */
    char pad_10[0x14];
    float fullSize;                         /* 0x24 */
    char pad_28[0xC];
} FlameCard;

typedef struct FlameWallState {
    FlameCard flames[8];                    /* 0x000 */
    float numFlames;                        /* 0x1A0 */
} FlameWallState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;
    char pad_40[0x18];
    FlameWallState *state;                  /* 0x58 */
    char pad_5C[0x14];
    float progress;                         /* 0x70 */
} Moby;

/* Units per frame, and the distance covered while the progress goes from 0 to 1. */
#define FLAME_WALL_SPEED (19.0f * (1.0f / 50.0f))
#define FLAME_WALL_DISTANCE 40.0f

extern void FlameWall_Position__FP4Mobyff(Moby *self, float radius, float angle);
extern void FlameWall_Collision__FP4Mobyff(Moby *self, float radius, float angle);

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void FlameWall_Move__FP4Mobyb(Moby *self, int collide)
{
    FlameWallState *state = self->state;
    float angle = 0.186750218f;
    float radius = 5.0f;
    float scale;
    int i;

    self->progress += FLAME_WALL_SPEED / FLAME_WALL_DISTANCE;
    if (self->progress > 1.0f)
        self->progress = 1.0f;
    radius += self->progress * 15.0f;
    angle += self->progress * 0.214675501f;
    scale = self->progress * 0.7f + 0.8f;
    for (i = 0; i < 8; i++)
        state->flames[i].size = scale * state->flames[i].fullSize;
    AddScaled(&self->pos, &self->pos, &self->forward, FLAME_WALL_SPEED);
    FlameWall_Position__FP4Mobyff(self, radius, angle);
    if (collide)
        FlameWall_Collision__FP4Mobyff(self, radius, angle);
}
