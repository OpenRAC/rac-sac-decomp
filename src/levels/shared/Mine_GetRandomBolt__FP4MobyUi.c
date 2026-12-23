/* Mine_GetRandomBolt__FP4MobyUi -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random direction around the player for one of the mine's electric
 * bolts and stores the point where it meets the world; returns 0 if it hits nothing.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x78];
    VEC3 boltEnds[8];       /* 0x78 */
} MineState;

typedef struct {
    VEC4 right;             /* 0x00 */
    VEC4 forward;           /* 0x10 */
    VEC4 up;                /* 0x20 */
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    MineState *state;       /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x168];
    float speed;            /* 0x168 */
    char pad_16C[0x260 - 0x16C];
    Moby *moby;             /* 0x260 */
} PLAYER;

typedef struct {
    VEC3 normal;            /* 0x00 */
    int pad_0C;
    Moby *moby;             /* 0x10 */
    int type;               /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L03_002D1D08;

extern int rand(void);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ float RandomRange(float min, float range)
{
    return (float)rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int Mine_GetRandomBolt__FP4MobyUi(Moby *self, unsigned int index)
{
    MineState *state = self->state;
    VEC3 dir = D_L03_002D1D08;
    CollSurfaceInfo info;
    float distance;

    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&dir, &dir, (VEC3 *)&g_pActivePlayer->moby->up, RandomRange(-1.57079637f, 3.14159274f));
    AddScaled(&dir, (VEC3 *)&g_pActivePlayer->moby->up, g_pActivePlayer->speed * 4.0f * 4.0f);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &self->pos, &dir, 4.0f, 0x28, 0, 0, 0)) {
        Scale(&state->boltEnds[index], &dir, distance);
        Add(&state->boltEnds[index], &state->boltEnds[index], &self->pos);
        return 1;
    }
    return 0;
}
