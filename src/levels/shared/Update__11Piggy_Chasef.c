/* Update__11Piggy_Chasef -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs towards the target, or gives it up when it is no longer active.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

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

struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    PiggyData *data;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Chase {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Chase;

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

extern PiggySpeed D_L03_002D78A8;

extern int NavCollision_GoToPoint__FP12NavCollisionP7MATRIX4PC4VEC3PC18NavCollisionParamsP17NavCollisionFloor(NavCollision *self, Moby *moby, const VEC3 *point, const void *params, NavCollisionFloor *floor);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(Piggy_Chase *self, const AnimData *anim, int restart, int loop, float time);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Update__11Piggy_Chasef(Piggy_Chase *self, float dt)
{
    Moby *moby = self->machine->moby;
    PiggyData *data = moby->data;
    const PiggySpeed *speed = &D_L03_002D78A8;
    NavCollisionFloor floor;
    VEC3 point;

    if (data->target == 0) {
        return;
    }
    if ((data->target->flags & 0xF) != 1) {
        data->target = 0;
        return;
    }
    AddScaled(&point, &data->target->pos, &moby->row[2], 0.01f);
    NavCollision_GoToPoint__FP12NavCollisionP7MATRIX4PC4VEC3PC18NavCollisionParamsP17NavCollisionFloor(&data->collision, moby, &point, speed, &floor);
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != speed->anim->anim) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, speed->anim, 0, 1, 0.0f);
    }
}
