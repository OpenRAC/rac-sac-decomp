/* UpdatePoints__11MobyShocked -- 1352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the arc with the moby: every third point follows its bone, and the two
 * points between two of these are spread around the line that joins them.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct MobyShockedConfig {
    int duration;                           /* 0x00 */
    float width;                            /* 0x04 */
    float widthNoise;                       /* 0x08 */
    float radius;                           /* 0x0C */
    int intervalMin;                        /* 0x10 */
    int intervalMax;                        /* 0x14 */
    unsigned int color;                     /* 0x18 */
    const int *bones;                       /* 0x1C, ends with -1, or none */
} MobyShockedConfig;

typedef struct ShockPoint {
    VEC3 pos;                               /* 0x00 */
    unsigned int bone;                      /* 0x0C */
    float along;                            /* 0x10, place between the parent bone and the bone */
    float sparkTime;                        /* 0x14 */
} ShockPoint;

typedef struct MobyShocked {
    int unk_00;
    int unk_04;
    const struct MobyShockedVtbl *vtable;   /* 0x08 */
    const MobyShockedConfig *config;        /* 0x0C */
    ShockPoint points[7];                   /* 0x10 */
    int interval;                           /* 0xB8 */
    int boneCount;                          /* 0xBC */
    unsigned int texOffset;                 /* 0xC0 */
    unsigned char sparks;                   /* 0xC4 */
    int time;                               /* 0xC8 */
    Moby *moby;                             /* 0xCC */
    Moby *source;                           /* 0xD0 */
    float damage;                           /* 0xD4 */
    int strength;                           /* 0xD8 */
    unsigned int damageFlags;               /* 0xDC */
    struct PLAYER *player;                  /* 0xE0 */
} MobyShocked;

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
struct Moby { MATRIX4 matrix; };

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, unsigned char world);
extern MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, unsigned char world);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.65661287e-10f);
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    Set(out, v->x * s, v->y * s, v->z * s);
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float turn, cosTurn, sinTurn, ring;

    out->z = rand() * (2.0f * 4.65661287e-10f) - 1.0f;
    turn = rand() * (6.2831855f * 4.65661287e-10f) - 3.14159274f;
    cosTurn = cosf(turn);
    sinTurn = SineOf(turn, cosTurn);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosTurn * ring;
    out->y = sinTurn * ring;
}

/* Places a point between its parent bone and its bone, in the world. */
static __inline__ void FollowBone(MobyShocked *self, int i)
{
    const MATRIX4 *bone = ANIM_GetBoneMatrix__FPC4MobyUib(self->moby, self->points[i].bone, 0);
    const MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(self->moby, self->points[i].bone, 0);
    const VEC4 *from = &parent->row[3];
    const VEC4 *to = &bone->row[3];
    float along = self->points[i].along;
    VEC4 pos;

    pos.w = 1.0f;
    pos.x = to->x - from->x;
    pos.y = to->y - from->y;
    pos.z = to->z - from->z;
    pos.x *= along;
    pos.y *= along;
    pos.z *= along;
    pos.x += from->x;
    pos.y += from->y;
    pos.z += from->z;
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &self->moby->matrix, &pos);
    Set(&self->points[i].pos, pos.x, pos.y, pos.z);
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    Set(out, (b->x - a->x) * t + a->x, (b->y - a->y) * t + a->y, (b->z - a->z) * t + a->z);
}

void UpdatePoints__11MobyShocked(MobyShocked *self)
{
    int i;

    if (self->moby == 0) {
        return;
    }
    for (i = 0; i < 7; i += 3) {
        FollowBone(self, i);
    }
    for (i = 0; i < 6; i += 3) {
        VEC3 offset;
        float firstPart, secondPart;

        firstPart = RandomRange(0.25f, 0.45f);
        Lerp(&self->points[i + 1].pos, &self->points[i].pos, &self->points[i + 3].pos, firstPart);
        RandomDirection(&offset);
        Scale(&offset, &offset, RandomRange(0.025f, self->config->radius));
        Add(&self->points[i + 1].pos, &self->points[i + 1].pos, &offset);
        secondPart = RandomRange(0.55f, 0.75f);
        Lerp(&self->points[i + 2].pos, &self->points[i].pos, &self->points[i + 3].pos, secondPart);
        RandomDirection(&offset);
        Scale(&offset, &offset, RandomRange(0.025f, self->config->radius));
        Add(&self->points[i + 2].pos, &self->points[i + 2].pos, &offset);
    }
}
