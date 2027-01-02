/* ElectroBall_Update__FP4Mobyf -- 608 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves an electro ball with its target, shocks the enemies in range and keeps its two bolts alive.
 * The ball is destroyed when its time is up or its target is going away.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

typedef struct ElectroBall {
    struct PLAYER *player;      /* 0x00 */
    unsigned int bolts[2];      /* 0x04 */
    float boltTimers[2];        /* 0x0C */
    struct Moby *target;        /* 0x14 */
    float boltRange;            /* 0x18 */
    int pad_1C;
    int damageId;               /* 0x20 */
    float shockRange;           /* 0x24 */
} ElectroBall;

typedef struct MobyType {
    char pad_00[0x20];
    void *hit;                  /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    float pad_3C;
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    ElectroBall *vars;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

extern const char D_L03_002D1630[];     /* "SHOCKROCKET_BOLT" */
extern int rand(void);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void ElectroBall_ShockMoby__FP4MobyT0(Moby *self, Moby *victim);
extern void *ShockBoltData_GetPointer__FUi(unsigned int bolt);
extern unsigned int ShockBoltData_Random__FP4VEC3f(VEC3 *pos, float range);
extern void ShockBoltData_Update__FUiP4VEC3(unsigned int bolt, VEC3 *pos);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void MoveToTarget(Moby *self, const Moby *target)
{
    VEC3 pos;

    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, &pos, 0, 0);
    Copy(&self->pos, &pos);
}

void ElectroBall_Update__FP4Mobyf(Moby *self, float dt)
{
    ElectroBall *ball;
    unsigned int i;

    PROFILER_BeginBlock__FPCcUi(D_L03_002D1630, 1);
    ball = self->vars;
    if (self->timer > 0.0f) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            PROFILER_EndBlock__FPCc(D_L03_002D1630);
            return;
        }
    }
    if (ball->target != 0) {
        if (ball->target->flags & 6) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            PROFILER_EndBlock__FPCc(D_L03_002D1630);
            return;
        }
        MoveToTarget(self, ball->target);
    }
    if (ball->shockRange != 0.0f) {
        Moby *hits[2];
        unsigned int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(hits, 2, &self->pos, ball->shockRange, 0x129, 0x101, 2, 1);

        for (i = 0; i < count; i++) {
            if (hits[i]->type->hit != 0)
                ElectroBall_ShockMoby__FP4MobyT0(self, hits[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        if (ShockBoltData_GetPointer__FUi(ball->bolts[i]) == 0) {
            ball->boltTimers[i] -= 1.0f;
            if (ball->boltTimers[i] <= 0.0f) {
                ball->bolts[i] = ShockBoltData_Random__FP4VEC3f(&self->pos, ball->boltRange);
                ball->boltTimers[i] = rand() * 6.0f * 4.65661287e-10f;
            }
        }
        ShockBoltData_Update__FUiP4VEC3(ball->bolts[i], &self->pos);
    }
    PROFILER_EndBlock__FPCc(D_L03_002D1630);
}
