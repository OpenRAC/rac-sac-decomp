/* ShockRocketShot_Spawn__FP6PLAYERPC4VEC3T1UsP4Mobybff -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shock rocket shot: fills in its content, attaches the electro ball
 * and turns the shot along its direction. Returns 0 when no moby is free.
 *
 * As in the original code, the w of the right and up rows is set to zero twice.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

struct Moby;

typedef struct ShockRocketShotContent {
    char pad_00[8];
    int ball; /* 0x08 */
    char pad_0C[0xC];
    struct Moby *target; /* 0x18 */
    VEC3 direction;      /* 0x1C */
    char pad_28[4];
    float pitch;          /* 0x2C */
    float yaw;            /* 0x30 */
    unsigned short level; /* 0x34 */
    unsigned short flag;  /* 0x36 */
    char pad_38[4];
    int field_3C;   /* 0x3C */
    int field_40;   /* 0x40 */
    float field_44; /* 0x44 */
    float field_48; /* 0x48 */
} ShockRocketShotContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    ShockRocketShotContent *state; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

extern const MATRIX4 g_identityMatrix;
extern const float D_L03_002D8458[];

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern int ElectroBall_Spawn__FP4Mobyff17WEAPSTAT_DamageIDfP6PLAYER(Moby *moby, float time, float size, int damageId, float damage, PLAYER *player);
extern void VEC_DirToYawPitch__FPfT0PC4VEC3(float *yaw, float *pitch, const VEC3 *dir);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

Moby *ShockRocketShot_Spawn__FP6PLAYERPC4VEC3T1UsP4Mobybff(PLAYER *player, const VEC3 *pos, const VEC3 *direction, unsigned short level, Moby *target, int flag, float field_44, float field_48)
{
    Moby *shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x61BAEDB7, 0x61BAEDB7, &g_identityMatrix, 0);

    if (shot != 0) {
        ShockRocketShotContent *content = shot->state;

        content->field_44 = field_44;
        content->field_48 = field_48;
        content->target = target;
        Copy(&content->direction, direction);
        content->level = level;
        content->flag = flag;
        content->ball = ElectroBall_Spawn__FP4Mobyff17WEAPSTAT_DamageIDfP6PLAYER(shot, -1.0f, D_L03_002D8458[content->level], 0, 0.0f, player);
        shot->matrix.right.w = 0.0f;
        shot->matrix.up.w = 0.0f;
        shot->matrix.forward.w = 0.0f;
        shot->matrix.pos.w = 1.0f;
        Copy((VEC3 *)&shot->matrix.forward, &content->direction);
        Cross((VEC3 *)&shot->matrix.right, (const VEC3 *)&player->moby->matrix.up, (const VEC3 *)&shot->matrix.forward);
        shot->matrix.right.w = 0.0f;
        Normalize((VEC3 *)&shot->matrix.right);
        Cross((VEC3 *)&shot->matrix.up, (const VEC3 *)&shot->matrix.forward, (const VEC3 *)&shot->matrix.right);
        shot->matrix.up.w = 0.0f;
        Copy((VEC3 *)&shot->matrix.pos, pos);
        VEC_DirToYawPitch__FPfT0PC4VEC3(&content->yaw, &content->pitch, &content->direction);
        content->field_3C = 0;
        content->field_40 = 0;
        return shot;
    }
    return 0;
}
