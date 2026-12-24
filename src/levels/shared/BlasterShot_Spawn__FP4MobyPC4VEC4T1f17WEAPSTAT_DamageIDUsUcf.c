/* BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a blaster shot at the position, facing along the direction, and fills
 * its content. The first float argument is never read, as in the original; the
 * speed is computed from the range argument.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct BlasterShotContent {
    Moby *owner;                    /* 0x00 */
    void *vtable;                   /* 0x04 */
    char pad_08[4];
    int damageId;                   /* 0x0C */
    float speed;                    /* 0x10 */
    VEC3 velocity;                  /* 0x14 */
    unsigned int level;             /* 0x20 */
    float range;                    /* 0x24 */
    unsigned char fromPlayer;       /* 0x28 */
    char pad_29[0x77];
    float angle;                    /* 0xA0 */
    float field_A4;                 /* 0xA4 */
    char pad_A8[4];
    unsigned char field_AC;         /* 0xAC */
} BlasterShotContent;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BlasterShotContent *content;    /* 0x58 */
    char pad_5C[0x14];
    float time;                     /* 0x70 */
};

extern const VEC3 G_UpVector;
extern float g_blasterShot_range;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, unsigned char group);
extern int rand(void);

static __inline__ void SetBasis(MATRIX4 *m, const VEC3 *up, const VEC4 *at, const VEC4 *pos)
{
    m->row[2].x = at->x;
    m->row[2].y = at->y;
    m->row[2].z = at->z;
    m->row[1].x = up->x;
    m->row[1].y = up->y;
    m->row[1].z = up->z;
    m->row[0].x = up->y * at->z - up->z * at->y;
    m->row[0].y = up->z * at->x - up->x * at->z;
    m->row[0].z = up->x * at->y - up->y * at->x;
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
    m->row[3].w = pos->w;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

Moby *BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(Moby *owner, const VEC4 *pos,
    const VEC4 *dir, float unused, int damageId, unsigned short level, unsigned char fromPlayer,
    float range)
{
    MATRIX4 m;
    Moby *moby;
    float speed;

    SetBasis(&m, &G_UpVector, dir, pos);
    speed = g_blasterShot_range * range / 10.0f;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x056F654E, 0, &m, 0);
    if (moby != 0) {
        BlasterShotContent *shot = moby->content;

        Scale(&shot->velocity, speed, dir);
        moby->mode = 1;
        moby->time = 0.0f;
        shot->damageId = damageId;
        shot->fromPlayer = fromPlayer;
        shot->owner = owner;
        shot->level = level;
        shot->range = range;
        shot->speed = speed;
        shot->angle = RandomRange(-3.14159274f, 3.14159274f);
        shot->field_A4 = speed;
        shot->field_AC = 0;
        CopyVec4(&moby->pos, pos);
    }
    return moby;
}
