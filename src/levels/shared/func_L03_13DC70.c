/* func_L03_13DC70 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flattens the player's move direction onto the surface of the magnetic boots,
 * walks until the given animation time and returns the reversed heading.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct {
    char pad_000[0xF8];
    VEC3 heading;            /* 0x0F8 */
    char pad_104[4];
    VEC3 moveDir;            /* 0x108 */
    char pad_114[0x24];
    float speed;             /* 0x138 */
    char pad_13C[0x28];
    float unk_164;           /* 0x164 */
    char pad_168[0x84];
    VEC4 up;                 /* 0x1EC */
    char pad_1FC[0x64];
    Moby *moby;              /* 0x260 */
    char pad_264[0x18];
    VEC3 wishDir;            /* 0x27C */
} PLAYER;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(PLAYER *player, VEC4 *up);

static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Vec3Scale(VEC3 *out, float s, const VEC3 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3Neg(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void ProjectOnPlane(VEC3 *out, const VEC3 *v, const VEC3 *normal)
{
    VEC3 along;

    Vec3Scale(&along, Vec3Dot(v, normal), normal);
    Vec3Sub(out, v, &along);
}

void func_L03_13DC70(PLAYER *player, VEC3 *out, float stopTime, float speed)
{
    float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

    ProjectOnPlane(&player->moveDir, &player->wishDir, (VEC3 *)&player->up);
    player->unk_164 = 1.0f;
    if (time < stopTime)
        player->speed = speed;
    else
        player->speed = 0.0f;
    MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(player, &player->up);
    Vec3Neg(out, &player->heading);
}
