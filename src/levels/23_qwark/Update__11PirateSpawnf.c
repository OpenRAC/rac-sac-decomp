/* Update__11PirateSpawnf -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the pirate from its spawn point to its landing point and keeps it on the
 * floor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    void *state;                            /* 0x58 */
} Moby;

typedef struct SpawnData {
    float time;                             /* 0x00 */
    float speed;                            /* 0x04 */
    VEC3 start;                             /* 0x08 */
    VEC3 end;                               /* 0x14 */
} SpawnData;

typedef struct StateMachine {
    char pad_00[0x0C];
    SpawnData *data;                        /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const void *config;                     /* 0x0C */
} State;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void MOBY_Moved__FP4Moby(Moby *moby);

/* A smooth step from one value to another. */
static __inline__ float Ease(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

static __inline__ void EaseVec3(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = Ease(&from->x, &to->x, t);
    out->y = Ease(&from->y, &to->y, t);
    out->z = Ease(&from->z, &to->z, t);
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void CopyVec4(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

void Update__11PirateSpawnf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    SpawnData *data = self->machine->data;
    VEC4 pos;

    data->time += data->speed;
    if (data->time > 1.0f)
        data->time = 1.0f;
    EaseVec3((VEC3 *)&moby->pos, &data->start, &data->end, data->time);
    CopyVec4(&pos, &moby->pos);
    pos.y += 1.0f;
    if ((unsigned char)GU_ClampToFloor__FP4VEC3fPfb(&pos, 2.0f, 0, 1))
        CopyVec3((VEC3 *)&moby->pos, (VEC3 *)&pos);
    MOBY_Moved__FP4Moby(moby);
}
