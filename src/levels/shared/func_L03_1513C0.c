/* func_L03_1513C0 -- 924 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a chain of seven segments for one frame. Each segment is pulled toward a point ahead of
 * the one before it, bent toward the target when there is one, then kept at its fixed distance.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_00[0x180];
    VEC3 velocity;                          /* 0x180 */
} PLAYER;

typedef struct ChainSegment {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    char pad_18[0xC];
} ChainSegment;

typedef struct Chain {
    Moby *moby;                             /* 0x00 */
    char pad_04[8];
    int preview;                            /* 0x0C */
    char pad_10[8];
    ChainSegment segments[7];               /* 0x18 */
} Chain;

extern PLAYER *g_pActivePlayer;
extern VEC3 D_L03_002D8EF8;                 /* the direction used in place of the aim */
extern float D_L03_002D8ED8[7];             /* the length of each segment */
extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern MATRIX4 *PLAYER_GetAimMatrix__Fv(void);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern float sqrtf(float x);
extern void func_L03_151760(ChainSegment *segment, const VEC3 *target, const VEC3 *push);
extern void func_L03_151870(VEC3 *pos, const VEC3 *from, float length);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Sub(VEC3 *v, const VEC3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Along(VEC3 *out, const VEC3 *from, const VEC3 *dir, float length)
{
    out->x = from->x + dir->x * length;
    out->y = from->y + dir->y * length;
    out->z = from->z + dir->z * length;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float inv;

        inv = sqrtf(lengthSq);
        inv = 1.0f / inv;
        Scale(v, inv);
    }
}

/* Keeps the part of v that runs along dir. */
static __inline__ void Project(VEC3 *v, const VEC3 *dir)
{
    float d = Dot(v, dir);

    v->x = d * dir->x;
    v->y = d * dir->y;
    v->z = d * dir->z;
}

void func_L03_1513C0(Chain *self, const VEC3 *start, const Moby *target)
{
    VEC3 dir;
    VEC3 previous;
    VEC3 push;
    VEC3 goal;
    VEC3 toTarget;
    PLAYER *player;
    int i;

    if (self->preview) {
        player = g_pActivePlayer;
    } else {
        player = MOBY_GetOwner__FPC4Moby(self->moby);
    }
    if (player) {
        PLAYER_GetAimMatrix__FP6PLAYER(player);
        if (self->preview) {
            Copy(&dir, &D_L03_002D8EF8);
        } else {
            Copy(&dir, (VEC3 *)&PLAYER_GetAimMatrix__Fv()->row[2]);
        }
        Copy(&previous, start);
        Copy(&push, &player->velocity);
        Project(&push, &dir);
        for (i = 0; i < 7; i++) {
            if (target) {
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, &toTarget, 0, 0);
                Sub(&toTarget, &previous);
                Normalize(&toTarget);
                Add(&toTarget, &dir);
                Normalize(&toTarget);
                Along(&goal, &previous, &toTarget, D_L03_002D8ED8[i]);
            } else {
                Along(&goal, &previous, &dir, D_L03_002D8ED8[i]);
            }
            func_L03_151760(&self->segments[i], &goal, &push);
            func_L03_151870(&self->segments[i].pos, &previous, D_L03_002D8ED8[i]);
            Copy(&previous, &self->segments[i].pos);
        }
    }
}
