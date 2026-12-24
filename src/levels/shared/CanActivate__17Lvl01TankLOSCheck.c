/* CanActivate__17Lvl01TankLOSCheck -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the alert level is at its highest, tells whether something stands between
 * the tank's gun and its target. The tank itself is left out of the test.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AlertData {
    char pad_00[0x10];
    int level;                      /* 0x10 */
} AlertData;

typedef struct AlertInfo {
    AlertData *data;                /* 0x00 */
} AlertInfo;

typedef struct EnemyData {
    char pad_00[0xC];
    unsigned short collisionFilter; /* 0x0C */
} EnemyData;

typedef struct TankContent {
    char pad_00[0x8];
    EnemyData enemy;                /* 0x08 */
} TankContent;

typedef struct Moby {
    float matrix[4][4];             /* 0x00 */
    char pad_40[0x18];
    TankContent *state;             /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct TankLOSCheck {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x8];
    AlertInfo *alert;               /* 0x10 */
} TankLOSCheck;

extern const VEC3 D_L01_002A89A8;
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *out);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

static __inline__ int IsAtLevel(const AlertData *data, int level)
{
    return data->level == level;
}

int CanActivate__17Lvl01TankLOSCheck(TankLOSCheck *self)
{
    if (IsAtLevel(self->alert->data, 3)) {
        Moby *moby = self->machine->moby;
        TankContent *content = moby->state;
        EnemyData *enemy;
        VEC3 aim;
        VEC3 muzzle;
        VEC3 offset;
        unsigned char blocked;

        ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &aim);
        offset = D_L01_002A89A8;
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, moby, &offset);
        enemy = &content->enemy;
        enemy->collisionFilter |= 8;
        blocked = MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, &aim, 0) ^ 1;
        enemy->collisionFilter &= ~8;
        return blocked;
    }
    return 0;
}
