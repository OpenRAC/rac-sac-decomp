/* PostAnimCallback__11WeaponPunchP4Moby -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Outside first person, places the two held weapons on the bones named by the
 * configuration, then turns the second one half a turn around the third
 * axis of its own matrix.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct PunchConfig PunchConfig;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
    Moby *secondWeapon;             /* 0x3B8 */
} PLAYER;

typedef struct WeaponPunchConfig {
    int weaponMode;                 /* 0x00 */
    int weaponState;                /* 0x04 */
    unsigned int weaponBone;        /* 0x08 */
    unsigned int secondBone;        /* 0x0C */
    int resetWeapon;                /* 0x10 */
    const PunchConfig *punch;       /* 0x14 */
} WeaponPunchConfig;

typedef struct StateContext {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateContext;

typedef struct WeaponPunch {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[0x14];
    const WeaponPunchConfig *config; /* 0x1C */
} WeaponPunch;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int flag2);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z, float angle);
extern float sqrtf(float x);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC4 *in)
{
    Scale(out, in, 1.0f / Length(in));
}

void PostAnimCallback__11WeaponPunchP4Moby(WeaponPunch *self, Moby *moby)
{
    PLAYER *player = self->context->player;

    if (!FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        if (player->weapon) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &player->weapon->matrix, self->config->weaponBone, 1, 0);
            if (player->secondWeapon) {
                VEC3 axis;

                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &player->secondWeapon->matrix, self->config->secondBone, 1, 0);
                Normalize(&axis, &player->secondWeapon->matrix.row[2]);
                VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(&player->secondWeapon->matrix, axis.x, axis.y, axis.z, 3.14159274f);
            }
        }
    }
}
