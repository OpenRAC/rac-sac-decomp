/* IsShotClear__16StrafeController -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether nothing stands between the muzzle and the target. The enemy's own
 * collision is switched off during the test. For a moby without the enemy flag the enemy
 * pointer stays null and is used all the same.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                 /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                    /* 0x10 */
} MobyType;

typedef struct EnemyVtbl {
    char pad_00[0x10];
    short offset;                       /* 0x10 */
    void (*setFlags)(void *self, int mask, int flags); /* 0x14 */
} EnemyVtbl;

typedef struct Enemy {
    int field_00;                       /* 0x00 */
    const EnemyVtbl *vtbl;              /* 0x04 */
} Enemy;

typedef struct Moby {
    float matrix[16];                   /* 0x00 */
    MobyType *type;                     /* 0x40 */
    char pad_44[0x14];
    Enemy *enemy;                       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct StrafeConfig {
    char pad_00[0x18];
    VEC3 muzzle;                        /* 0x18 */
} StrafeConfig;

typedef struct StrafeController {
    char pad_00[0x4];
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x34];
    const StrafeConfig *config;         /* 0x3C */
} StrafeController;

extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *in);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int ignorePlayer);

static __inline__ int IsEnemy(const Moby *moby)
{
    return moby->type->info->flags & 0x4000;
}

static __inline__ Enemy *GetEnemy(Moby *moby)
{
    Enemy *enemy = 0;

    if (IsEnemy(moby)) {
        enemy = moby->enemy;
    }
    return enemy;
}

static __inline__ void SetFlags(Enemy *enemy, int mask, int flags)
{
    enemy->vtbl->setFlags((char *)enemy + enemy->vtbl->offset, mask, flags);
}

int IsShotClear__16StrafeController(StrafeController *self)
{
    VEC3 target;
    VEC3 muzzle;
    Moby *moby;
    Enemy *enemy;
    int clear;

    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &target);
    moby = self->machine->moby;
    enemy = GetEnemy(moby);
    SetFlags(enemy, -1, 8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, moby, &self->config->muzzle);
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, &target, 0);
    SetFlags(enemy, -9, 0);
    return clear;
}
