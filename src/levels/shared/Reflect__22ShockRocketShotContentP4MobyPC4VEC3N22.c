/* Reflect__22ShockRocketShotContentP4MobyPC4VEC3N22 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bounces a shock rocket shot off a surface: spawns a new shot one unit from
 * the old one along the reflected, almost level direction. The x and y of the
 * new position are stored as a copy first and again after the direction is added.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ShockRocketShotContent {
    char pad_00[0x1C];
    VEC3 direction; /* 0x1C */
    char pad_28[0xC];
    unsigned short level; /* 0x34 */
    unsigned short flag;  /* 0x36 */
    char pad_38[0xC];
    float field_44; /* 0x44 */
    float field_48; /* 0x48 */
} ShockRocketShotContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    ShockRocketShotContent *state; /* 0x58 */
} Moby;

struct PLAYER;

extern struct PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern void VEC_Reflect__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *dir, const VEC3 *normal);
extern Moby *ShockRocketShot_Spawn__FP6PLAYERPC4VEC3T1UsP4Mobybff(struct PLAYER *player, const VEC3 *pos, const VEC3 *direction, unsigned short level, Moby *target, int flag, float field_44, float field_48);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

void Reflect__22ShockRocketShotContentP4MobyPC4VEC3N22(ShockRocketShotContent *self, Moby *moby, const VEC3 *normal, const VEC3 *hitPos, const VEC3 *hitDir)
{
    ShockRocketShotContent *content = moby->state;
    struct PLAYER *player = g_pActivePlayer;
    VEC3 direction;
    VEC3 reflected;
    VEC3 pos;

    Copy(&direction, &content->direction);
    VEC_Reflect__FP4VEC3PC4VEC3T1(&reflected, &direction, normal);
    reflected.y = -0.01f;
    Scale(&reflected, 1.0f / Length(&reflected));
    Copy(&pos, &moby->pos);
    Add(&pos, &reflected);
    ShockRocketShot_Spawn__FP6PLAYERPC4VEC3T1UsP4Mobybff(player, &pos, &reflected, content->level, 0, content->flag != 0, content->field_44, content->field_48);
}
