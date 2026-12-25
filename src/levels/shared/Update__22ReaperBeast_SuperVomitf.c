/* Update__22ReaperBeast_SuperVomitf -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the aim point on the line to the target, at a distance held between
 * the configured limits, and runs the common projectile state.
 * The length of the vector is computed twice, for the limits and the scaling.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct {
    char pad_00[0x20];
    VEC3 aim;                   /* 0x20 */
} VomitData;

typedef struct {
    char pad_00[0xC];
    VomitData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    char pad_00[0xC];
    float maxRange;             /* 0x0C */
    float minRange;             /* 0x10 */
} VomitConfig;

typedef struct {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    char pad_08[0xC];
    const VomitConfig *config;  /* 0x14 */
} ReaperBeast_SuperVomit;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);
extern void Update__19ArenaFireProjectilef(ReaperBeast_SuperVomit *self, float dt);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float s = length / Length(v);

    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

void Update__22ReaperBeast_SuperVomitf(ReaperBeast_SuperVomit *self, float dt)
{
    Moby *moby = self->machine->moby;
    VomitData *data = self->machine->data;
    const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
    VEC3 delta;
    float range;

    Sub(&delta, target, &moby->pos);
    range = Length(&delta);
    range = *Clamp(&range, &self->config->minRange, &self->config->maxRange);
    SetLength(&delta, &delta, range);
    Add(&data->aim, &moby->pos, &delta);
    Update__19ArenaFireProjectilef(self, dt);
}
