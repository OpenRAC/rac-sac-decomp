/* JackCard_UpdateBlow__FP4Moby -- 692 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a card that was blown away: moves it along its left axis and, when
 * the way it covered meets something, damages it or sticks a static card there.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int pad_0C;
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct MobyType {
    char pad_00[0x20];
    void (*hit)(struct Moby *moby, float damage, int type, int strength, const VEC4 *pos,
               const VEC4 *dir, struct Moby *source);   /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct CardState {
    char pad_00[0x18];
    VEC3 pos;                       /* 0x18 */
} CardState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    CardState *state;               /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern float sqrtf(float x);
extern int rand(void);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b,
    const Moby *ignore, unsigned int c, unsigned int d);
extern void JackCard_EmitStaticCard__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void JackCard_BlowUpdateMatrix__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

/* Scales a vector to unit length and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float RandomUpTo(float limit)
{
    return (float)rand() * 4.656612873077392578125e-10f * limit;
}

/* Tests a stretch of a card's way against the mobys and the world. */
static __inline__ unsigned char CastRay(float *hit, CollSurfaceInfo *info, const VEC3 *from,
                                        const VEC3 *dir, float length)
{
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
        hit, info, from, dir, length, 0x68, 0, 0, 0, 0);
}

static __inline__ void DamageMoby(Moby *moby, float damage, int type, int strength, const VEC4 *pos,
                                  const VEC4 *dir, Moby *source)
{
    moby->type->hit(moby, damage, type, strength, pos, dir, source);
}

void JackCard_UpdateBlow__FP4Moby(Moby *self)
{
    CardState *state = self->state;
    VEC4 from;
    VEC3 dir;
    CollSurfaceInfo info;
    float hit;
    float length;

    self->timer += 1.0f / 150.0f;
    CopyVec3((VEC3 *)&from, &state->pos);
    from.w = 1.0f;
    AddScaled(&state->pos, &state->pos, (VEC3 *)&self->left, 48.0f * (1.0f / 50.0f));
    SubVec3(&dir, &state->pos, (VEC3 *)&from);
    length = Normalize(&dir);
    if (CastRay(&hit, &info, (VEC3 *)&from, &dir, length)) {
        if (info.type == 2 && (info.moby->type->id == 0xFBD8CFB5 || info.moby->type->id == 0x28130DD7)) {
            DamageMoby(info.moby, 0.5f, 1, 2, &from, &self->up, self);
        } else {
            AddScaled((VEC3 *)&self->pos, (VEC3 *)&from, &dir, hit - RandomUpTo(0.1f));
            JackCard_EmitStaticCard__FP4Moby(self);
        }
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        JackCard_BlowUpdateMatrix__FP4Moby(self);
    }
}
