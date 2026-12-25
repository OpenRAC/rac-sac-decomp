/* Begin__20OperaButterflyWander -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the flight animation and looks, in up to ten tries, for a random point
 * on the stage that is more than four units away on the ground plane; the
 * butterfly flies to the last point tried. The result of setting the target is
 * not used. The remembered position is cleared.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct AnimSet {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimSet;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    AnimSet *anim;                  /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct WanderData {
    VEC2 lastPos;                   /* 0x00 */
} WanderData;

typedef struct StateMachine {
    char pad_00[0xC];
    WanderData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct OperaButterflyWander {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
} OperaButterflyWander;

extern const VEC3 g_zeroVec3;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void OperaController_BoundPointLoose__FP4VEC3(VEC3 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

static __inline__ float RandFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandRange(float min, float max)
{
    return RandFloat() * (max - min) + min;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void SetFlat(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

void Begin__20OperaButterflyWander(OperaButterflyWander *self)
{
    Moby *moby = self->machine->moby;
    WanderData *data = self->machine->data;
    Navigate *navigate = moby->navigate;
    VEC3 target;
    unsigned int i;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 14, 0.125f, 0, 1, 0.0f);
    moby->anim->rate = 0.75f;
    for (i = 0; i < 10; i++) {
        float angle = RandFloat() * 2.0f * 3.1415927f;
        float distance;

        target.x = cosf(angle);
        target.z = sinf(angle);
        distance = RandRange(0.0f, 20.0f);
        target.x *= distance;
        target.z *= distance;
        target.y = moby->pos.y;
        OperaController_BoundPointLoose__FP4VEC3(&target);
        if (!(DistanceSq(&target, &moby->pos) <= 16.0f)) {
            break;
        }
    }
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target, 1);
    SetFlat(&data->lastPos, &g_zeroVec3);
}
