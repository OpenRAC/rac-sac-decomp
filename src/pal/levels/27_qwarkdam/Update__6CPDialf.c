/* Update__6CPDialf -- 532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the pirate from its start position to the suction point of the lawnmower
 * with a smooth start and end, and destroys it when the time is over.
 * The call that gets the suction point returns whether the lawnmower is active;
 * that result is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct DialData {
    VEC3 startPos;              /* 0x00 */
    float time;                 /* 0x0C */
} DialData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    DialData *data;             /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int DamLawnmower_GetSuckPos__FP4VEC3(VEC3 *pos);

static __inline__ float SmoothLerp(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

static __inline__ void SmoothLerpVec3(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = SmoothLerp(&from->x, &to->x, t);
    out->y = SmoothLerp(&from->y, &to->y, t);
    out->z = SmoothLerp(&from->z, &to->z, t);
}

void Update__6CPDialf(State *self, float elapsed)
{
    DialData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->time += 1.0f / (0.2f * 25.0f);
    if (data->time > 1.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self->machine->moby, 1, 1, 1);
    } else {
        VEC3 suckPos;

        DamLawnmower_GetSuckPos__FP4VEC3(&suckPos);
        SmoothLerpVec3(&moby->pos, &data->startPos, &suckPos, data->time);
    }
}
