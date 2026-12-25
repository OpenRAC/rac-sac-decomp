/* Begin__12ArenaRetreat -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the retreat: plays its animation and navigates to a point behind the
 * enemy, measured from the position of the target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct AnimData AnimData;
typedef struct NavigateParams NavigateParams;
typedef struct NavSpring NavSpring;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct RetreatData {
    float fallSpeed;                /* 0x00 */
    VEC4 target;                    /* 0x04 */
    int moving;                     /* 0x14 */
} RetreatData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    RetreatData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
    char mover[4];                  /* 0x28 */
} ArenaStateMachine;

typedef struct ArenaRetreatConfig {
    const AnimData *anim;           /* 0x00 */
    float distance;                 /* 0x04 */
    unsigned int breakRadius;       /* 0x08 */
    const NavigateParams *navParams;/* 0x0C */
    const NavSpring *navSpring;     /* 0x10 */
} ArenaRetreatConfig;

typedef struct ArenaRetreat {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x8];
    Navigate *navigate;             /* 0x10 */
    const ArenaRetreatConfig *config;   /* 0x14 */
} ArenaRetreat;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaRetreat *self, const AnimData *anim, int restart, int loop, float time);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void func_L03_155930(Moby *moby, Navigate *navigate, const VEC4 *pos);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void AddScaledXZ(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->z * scale;
}

void Begin__12ArenaRetreat(ArenaRetreat *self)
{
    RetreatData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->moving = 1;
    data->fallSpeed = 0.0f;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.0f);
    SetPoint(&data->target, ENEMYTARGET_GetTargetPos__FUi(0));
    AddScaledXZ(&data->target, &moby->forward, -self->config->distance);
    func_L03_155930(moby, self->navigate, &data->target);
}
