/* Begin__13ArenaPlayAnim -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of this arena behavior. When the enemy does not face its target,
 * the turning animation is played instead, if there is one.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct AnimData {
    int anim;                       /* 0x00 */
    float speed;                    /* 0x04 */
    float blend;                    /* 0x08 */
} AnimData;

typedef struct ArenaPlayAnimConfig {
    const AnimData *anim;           /* 0x00 */
    int unk_04;                     /* 0x04 */
    unsigned char randomStart;      /* 0x08 */
    unsigned char unk_09;           /* 0x09 */
    unsigned char canTurn;          /* 0x0A */
    const AnimData *turnAnim;       /* 0x0C */
    float minFacing;                /* 0x10 */
} ArenaPlayAnimConfig;

typedef struct ArenaPlayAnimData {
    float startX;                   /* 0x00 */
    float startZ;                   /* 0x04 */
    int unk_08;                     /* 0x08 */
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
    unsigned char facing;           /* 0x15 */
    unsigned char unk_16;           /* 0x16 */
} ArenaPlayAnimData;

typedef struct ArenaOwner {
    char pad_00[0xC];
    ArenaPlayAnimData *data;        /* 0x0C */
    Moby *moby;                     /* 0x10 */
} ArenaOwner;

typedef struct ArenaPlayAnim {
    int unk_00;                     /* 0x00 */
    ArenaOwner *owner;              /* 0x04 */
    int unk_08;                     /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
    const ArenaPlayAnimConfig *config; /* 0x10 */
} ArenaPlayAnim;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);
extern int rand(void);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaPlayAnim *self, const AnimData *anim, int restart, int loop, float time);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Vectors that are almost zero are left alone. */
static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float RandomFraction(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ int IsFacing(const Moby *moby, const VEC3 *direction, float minFacing)
{
    return direction->x * moby->matrix.row[2].x + direction->z * moby->matrix.row[2].z >= minFacing;
}

void Begin__13ArenaPlayAnim(ArenaPlayAnim *self)
{
    Moby *moby = self->owner->moby;
    ArenaPlayAnimData *data = self->owner->data;
    const VEC3 *pos = (const VEC3 *)&moby->matrix.row[3];
    VEC3 toTarget;
    int facing;

    data->startX = pos->x;
    data->startZ = pos->z;
    data->unk_10 = 0;
    data->unk_14 = 0;
    data->unk_16 = 0;
    data->unk_08 = 0;
    data->unk_0C = 0;
    Sub(&toTarget, ENEMYTARGET_GetTargetPos__FUi(0), pos);
    Normalize(&toTarget);
    facing = IsFacing(moby, &toTarget, self->config->minFacing);
    data->facing = facing;
    if (self->config->canTurn && self->config->turnAnim->anim != -1 && !(unsigned char)facing) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->turnAnim, 0, 1, 0.0f);
    } else {
        float start;

        if (self->config->randomStart)
            start = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, self->config->anim->anim) * RandomFraction();
        else
            start = 0.0f;
        if (self->config->anim->anim != -1)
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, start);
    }
}
