/* BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy has a clear shot from a point given in its own space
 * to the player's aim position. A flag of the enemy is raised during the test.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;       /* 0x10 */
} MobyType;

struct Enemy;

typedef struct EnemyVT {
    char pad_00[0x10];
    short setFlagsDelta;            /* 0x10 */
    short setFlagsIndex;
    int (*setFlags)(void *self, int mask, int flags);   /* 0x14 */
} EnemyVT;

typedef struct Enemy {
    char pad_00[4];
    EnemyVT *vt;                    /* 0x04 */
} Enemy;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    Enemy *state;                   /* 0x58 */
} Moby;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *out);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

static __inline__ Enemy *GetEnemy(Moby *self)
{
    Enemy *enemy = 0;

    if (self->type->collision->flags & 0x4000)
        enemy = self->state;
    return enemy;
}

int BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(Moby *self, const VEC3 *offset, int flag)
{
    VEC3 from;
    VEC3 to;
    Enemy *enemy;
    int clear;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from, &self->matrix, offset);
    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &to);
    enemy = GetEnemy(self);
    enemy->vt->setFlags((char *)enemy + enemy->vt->setFlagsDelta, -1, 8);
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(&from, &to, flag);
    enemy->vt->setFlags((char *)enemy + enemy->vt->setFlagsDelta, ~8, 0);
    return clear;
}
