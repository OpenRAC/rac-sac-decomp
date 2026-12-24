/* Reflect__18BlasterShotContentP4MobyPC4VEC3N22 -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a new shot that leaves the surface in the horizontal direction in which
 * this one is reflected. The last two vectors are never read.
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

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    BlasterShotContent *content;    /* 0x58 */
};

extern float sqrtf(float x);
extern void VEC_Reflect__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *v, const VEC3 *normal);
extern Moby *BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(Moby *owner,
    const VEC4 *pos, const VEC4 *dir, float speed, int damageId, unsigned short level,
    unsigned char fromPlayer, float range);

static __inline__ void SetLength(VEC4 *out, const VEC4 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

void Reflect__18BlasterShotContentP4MobyPC4VEC3N22(BlasterShotContent *self, Moby *moby,
    const VEC3 *normal, const VEC3 *point, const VEC3 *dir)
{
    BlasterShotContent *shot = moby->content;
    VEC4 newDir;

    VEC_Reflect__FP4VEC3PC4VEC3T1((VEC3 *)&newDir, &shot->velocity, normal);
    newDir.y = 0.0f;
    newDir.w = 1.0f;
    SetLength(&newDir, &newDir, 1.0f);
    BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(shot->owner, &moby->pos, &newDir,
        shot->speed, shot->damageId, shot->level, shot->fromPlayer, shot->range);
}
