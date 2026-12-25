/* PostAnimCallback__16WeaponAkimboIdleP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Outside first person, attaches both weapon models to their hand bones and
 * turns the second one by half a turn around its third axis.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby {
    MATRIX4 matrix;            /* 0x00 */
};

struct PLAYER {
    char pad_0[0x3B4];
    struct Moby *weapon;           /* 0x3B4 */
    struct Moby *secondWeapon;     /* 0x3B8 */
};

struct WeaponConfig {
    char pad_0[0xC];
    unsigned int bone;         /* 0xC */
    unsigned int secondBone;   /* 0x10 */
};

struct StateMachine {
    char pad_0[0x10];
    struct PLAYER *player;     /* 0x10 */
};

struct WeaponState {
    char pad_0[0x4];
    struct StateMachine *machine; /* 0x4 */
    char pad_8[0x4];
    struct WeaponConfig *config;  /* 0xC */
};

extern int FIRSTPERSON_IsActive__FP6PLAYER(struct PLAYER *player);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
    struct Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int absolute);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(
    MATRIX4 *matrix, float x, float y, float z, float angle);
extern float sqrtf(float x);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *out, const VEC4 *in)
{
    float scale = 1.0f / Length(in);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void PostAnimCallback__16WeaponAkimboIdleP4Moby(struct WeaponState *self, struct Moby *moby)
{
    struct PLAYER *player = self->machine->player;
    VEC3 axis;

    if (FIRSTPERSON_IsActive__FP6PLAYER(player) == 0) {
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &player->weapon->matrix, self->config->bone, 1, 0);
        if (player->secondWeapon != 0) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
                moby, &player->secondWeapon->matrix, self->config->secondBone, 1, 0);
            Normalize(&axis, &player->secondWeapon->matrix.row[2]);
            VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(
                &player->secondWeapon->matrix, axis.x, axis.y, axis.z, 3.14159274f);
        }
    }
}
