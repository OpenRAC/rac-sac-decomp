/* Update__28AmoeboidSmall_LaunchFromTubef -- 516 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves an enemy that was launched from a tube: it breaks what it touches and
 * falls until it lands on valid ground, plays the landing animation, then goes
 * back to its idle animation. An enemy that falls out of the world is destroyed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Sphere {
    float x;
    float y;
    float z;
    float radius;
} Sphere;

typedef struct AnimData AnimData;

typedef struct Joint {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} Joint;

typedef struct Model {
    char pad_00[0x58];
    Joint *joints;              /* 0x58 */
} Model;

typedef struct EnemyState {
    char pad_00[0x20];
    Model *model;               /* 0x20 */
    char pad_24[0x1C];
    int joint;                  /* 0x40 */
} EnemyState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    void *navigate;             /* 0x54 */
    EnemyState *state;          /* 0x58 */
} Moby;

typedef struct LaunchData {
    VEC3 velocity;              /* 0x00 */
    int phase;                  /* 0x0C */
    float radius;               /* 0x10 */
    unsigned char falling;      /* 0x14 */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *launch;         /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_LaunchFromTube {
    void *vtable;
    StateMachine *machine;      /* 0x04 */
} AmoeboidSmall_LaunchFromTube;

extern AnimData D_L03_002D4588;

extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern int GU_Fall__FP6SphereP4VEC3fii(Sphere *sphere, VEC3 *velocity, float dt, int a3, int a4);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(AmoeboidSmall_LaunchFromTube *self, const AnimData *anim, int restart, int loop, float time);
extern void BlendAnim__13ArenaBehaviorUiffbT4f(AmoeboidSmall_LaunchFromTube *self, unsigned int anim, float speed, float blend, int restart, int loop, float time);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

static __inline__ Joint *GetJoint(const Model *model, int index)
{
    return &model->joints[index];
}

static __inline__ void SetCenter(Sphere *sphere, const VEC4 *center)
{
    sphere->x = center->x;
    sphere->y = center->y;
    sphere->z = center->z;
}

static __inline__ void SetPosition(VEC4 *pos, const Sphere *sphere)
{
    pos->x = sphere->x;
    pos->y = sphere->y;
    pos->z = sphere->z;
}

void Update__28AmoeboidSmall_LaunchFromTubef(AmoeboidSmall_LaunchFromTube *self, float dt)
{
    LaunchData *launch = self->machine->launch;
    Moby *moby = self->machine->moby;
    Sphere sphere;
    int landed;

    switch (launch->phase) {
    case 0:
        SetCenter(&sphere, &moby->pos);
        sphere.radius = launch->radius;
        sphere.y += launch->radius;
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, launch->radius, launch->radius, 0);
        landed = GU_Fall__FP6SphereP4VEC3fii(&sphere, &launch->velocity, 24.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x38, 0);
        if (!launch->falling && launch->velocity.y < 0.0f) {
            GetJoint(moby->state->model, moby->state->joint)->flags &= ~4;
            launch->falling = 1;
        }
        sphere.y -= launch->radius;
        SetPosition(&moby->pos, &sphere);
        if (landed && launch->falling) {
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(moby->navigate, &moby->pos, 0, 4);
            launch->phase = 1;
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4588, 0, 1, 0.0f);
        } else if (moby->pos.y < -1000.0f) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            BlendAnim__13ArenaBehaviorUiffbT4f(self, 0, 1.0f, 0.125f, 0, 1, 0.0f);
            launch->phase = 2;
        }
        break;
    }
}
