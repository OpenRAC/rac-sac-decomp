/* GoToPoint__12Piggy_WanderP4MobyPC4VEC317PiggyNormalSpeeds -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the pig towards a point at the given speed and keeps the matching
 * animation running, started at a random time.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct CollisionFilter {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    char pad_0E[2];
} CollisionFilter;

typedef struct NavCollision {
    char pad_00[0x44];
} NavCollision;

typedef struct PiggyData {
    char pad_00[8];
    CollisionFilter filter;         /* 0x08 */
    char pad_18[8];
    NavCollision collision;         /* 0x20 */
    int unk_64;                     /* 0x64 */
    Moby *target;                   /* 0x68 */
    int size;                       /* 0x6C */
    unsigned char scripted;         /* 0x70 */
} PiggyData;

typedef struct MobyFuncs {
    char pad_00[0x28];
    void (*moved)(Moby *self);       /* 0x28 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyFuncs *funcs;         /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    PiggyData *data;                /* 0x58 */
};

typedef struct Piggy_Wander Piggy_Wander;

typedef struct NavCollisionFloor {
    int unk_00[4];
} NavCollisionFloor;

typedef struct AnimData {
    int anim;                       /* 0x00 */
} AnimData;

typedef struct PiggySpeed {
    char params[0x3C];              /* 0x00 */
    const AnimData *anim;           /* 0x3C */
} PiggySpeed;

extern PiggySpeed D_L03_002D7828[];

extern int rand(void);
extern int NavCollision_GoToPoint__FP12NavCollisionP7MATRIX4PC4VEC3PC18NavCollisionParamsP17NavCollisionFloor(NavCollision *self, Moby *moby, const VEC3 *point, const void *params, NavCollisionFloor *floor);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(Piggy_Wander *self, const AnimData *anim, int restart, int loop, float time);

int GoToPoint__12Piggy_WanderP4MobyPC4VEC317PiggyNormalSpeeds(Piggy_Wander *self, Moby *moby, const VEC3 *point, int speedIndex)
{
    const PiggySpeed *speed = &D_L03_002D7828[speedIndex];
    PiggyData *data = moby->data;
    CollisionFilter *filter = &data->filter;
    NavCollisionFloor floor;
    int result;

    filter->flags |= 8;
    result = NavCollision_GoToPoint__FP12NavCollisionP7MATRIX4PC4VEC3PC18NavCollisionParamsP17NavCollisionFloor(&data->collision, moby, point, speed, &floor);
    filter->flags &= ~8;
    moby->type->funcs->moved(moby);
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != speed->anim->anim) {
        float duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, speed->anim->anim);

        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, speed->anim, 0, 1, duration * (rand() * (1.0f / 2147483648.0f)));
    }
    return result;
}
