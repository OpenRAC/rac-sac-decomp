/* Begin__20BoltThief_GetMadLoot -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the bolt thief to the last of the resting bolts found around it, starts
 * the walk at a random point of its animation and places the suction beams.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Navigate Navigate;

typedef struct BoltThiefState {
    char pad_00[0xC8];
    unsigned char field_C8;         /* 0xC8 */
} BoltThiefState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
} Moby;

/* What the state keeps while it runs: the ends of the two suction beams. */
typedef struct LootData {
    VEC3 leftNozzle;                /* 0x00 */
    VEC3 rightNozzle;               /* 0x0C */
    VEC3 leftReach;                 /* 0x18 */
    VEC3 rightReach;                /* 0x24 */
    float timer;                    /* 0x30 */
    unsigned char done;             /* 0x34 */
} LootData;

typedef struct StateMachine {
    char pad_00[0xC];
    LootData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct LootState {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} LootState;

extern const VEC3 D_L16_002B7710;
extern const VEC3 D_L16_002B7720;
extern const VEC3 D_L16_002B7730;
extern const VEC3 D_L16_002B7740;
extern unsigned int BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f(unsigned int *handles,
                                                              VEC3 *positions, int max,
                                                              const VEC3 *center,
                                                              float radiusSquared);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos,
                                                          unsigned char *moved, unsigned int flags);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix,
                                                      const VEC3 *v);
extern int rand(void);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

void Begin__20BoltThief_GetMadLoot(LootState *self)
{
    unsigned int handles[16];
    VEC3 positions[16];
    VEC4 target;
    Moby *moby = self->machine->moby;
    LootData *loot = self->machine->data;
    Navigate *navigate = moby->params;
    BoltThiefState *state = moby->state;
    const VEC3 *bolt = 0;
    unsigned int count;
    unsigned int i;

    loot->done = 0;
    loot->timer = 1.0f;
    count = BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f(
        handles, positions, 16, (const VEC3 *)&moby->matrix.row[3], 100.0f);
    for (i = 0; i != count; i++)
        bolt = &positions[i];
    SetPoint(&target, bolt);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &target, 0, 0);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, (const VEC3 *)&target, 1);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1,
                                       MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 8) * RandomUnit());
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&loot->rightNozzle, &moby->matrix, &D_L16_002B7710);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&loot->leftNozzle, &moby->matrix, &D_L16_002B7720);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&loot->rightReach, &moby->matrix, &D_L16_002B7730);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&loot->leftReach, &moby->matrix, &D_L16_002B7740);
    state->field_C8 = 1;
}
