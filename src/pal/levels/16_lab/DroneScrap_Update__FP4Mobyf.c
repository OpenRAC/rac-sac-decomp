/* DroneScrap_Update__FP4Mobyf -- 540 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a piece of drone scrap toward its spawner, which collects it on
 * arrival. Scrap that touches the player pushes him aside; it explodes when
 * the spawner is gone.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    int pad_2C;
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    struct ScrapState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct ScrapState {
    Moby *owner;                            /* 0x00 */
    const VEC3 *velocity;                   /* 0x04 */
} ScrapState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28C];
    VEC3 push;                              /* 0x2C8 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern void DroneScrap_Explode__FP4Moby(Moby *moby);
extern void DroneSpawner_CollectScrap__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float sqrtf(float x);

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

/* Flat direction from one point to another, over the full distance. */
static __inline__ void Direction(float *dir, const VEC3 *to, const VEC3 *from, float distSq)
{
    float inv;

    dir[0] = to->x - from->x;
    dir[1] = to->z - from->z;
    inv = 1.0f / sqrtf(distSq);
    dir[0] *= inv;
    dir[1] *= inv;
}

static __inline__ float Along(const VEC3 *axis, const float *dir)
{
    return axis->x * dir[0] + axis->z * dir[1];
}

static __inline__ void Push(VEC3 *v, const VEC3 *axis, float amount)
{
    v->x += axis->x * amount;
    v->z += axis->z * amount;
}

void DroneScrap_Update__FP4Mobyf(Moby *self, float dt)
{
    ScrapState *state = self->state;
    const VEC3 *playerPos;
    float distSq;

    if (!(state->owner->flags & 1)) {
        DroneScrap_Explode__FP4Moby(self);
        return;
    }
    Add(&self->pos, state->velocity);
    if (DistanceSquaredXZ(&self->pos, &state->owner->pos) <= 0.64f) {
        DroneSpawner_CollectScrap__FP4Moby(state->owner);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    playerPos = &g_pActivePlayer.player->pos;
    distSq = DistanceSquared(playerPos, &self->pos);
    if (distSq <= 0.25f) {
        float dir[2];
        float along;

        Direction(dir, playerPos, &self->pos, distSq);
        along = Along(&state->owner->up, dir);
        if (along > 0.0f)
            Push(&g_pActivePlayer.player->push, &state->owner->up, 6.0f * (1.0f / 50.0f));
        else
            Push(&g_pActivePlayer.player->push, &state->owner->up, -6.0f * (1.0f / 50.0f));
    }
}
