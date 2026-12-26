/* Arena4CameraBottom_Update__FP4Mobyf -- 2216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the arena's camera from side to side during the shame challenge. When it sees the player
 * without a towel it takes a picture, holds the game still for a moment, then lets it go on.
 *
 * As in the retail code, the position is kept aside and put back although nothing changes it in between,
 * and the fourth components of the matrix rows and of the scale copied to the model are never set.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Four rows of three floats, each padded to 16 bytes. */
typedef struct MATRIX43 {
    float m[4][4];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), src->m[0]);
    AVec3_FromRow(Row(m, 1), src->m[1]);
    AVec3_FromRow(Row(m, 2), src->m[2]);
    AVec3_FromRow(Row(m, 3), src->m[3]);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        Object_SetScale(object, &scale);
    else if (object->def->typeId == 0x6B11F90E)
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nextForm;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby {
    MATRIX43 mtx;                   /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    float alpha;                    /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[3];
    unsigned char glow;             /* 0x79 */
    char pad_7A;
    unsigned char section;          /* 0x7B */
    ApeObj *ownObject;              /* 0x7C */
};

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Gives the model of a moby the matrix of the moby. */
static __inline__ void Moby_UpdateObject(Moby *moby)
{
    ApeObj *object = moby->object;

    if (object != 0)
        Object_SetScaledMatrix(object, &moby->mtx);
}

typedef struct Flashlight Flashlight;

typedef struct CameraConfig {
    char pad_00[4];
    float limitIdle;                /* 0x04 */
    float limit;                    /* 0x08 */
    float period;                   /* 0x0C */
    float speed;                    /* 0x10 */
} CameraConfig;

typedef struct CameraVars {
    char pad_00[8];
    Moby *top;                      /* 0x08 */
    Flashlight *light;              /* 0x0C */
    char pad_10[0xC];
    float angle;                    /* 0x1C */
    unsigned char unk_20;
    unsigned char turnsUp;          /* 0x21 */
    char pad_22[2];
    unsigned int picture;           /* 0x24 */
} CameraVars;

typedef struct Player {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x852];
    unsigned short lockedPads;      /* 0xAB6 */
} Player;

/* The player on screen: one pointer. */
typedef struct PlayerRef {
    Player *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix4 {
    Vec4 right;                     /* 0x00 */
    Vec4 up;                        /* 0x10 */
    Vec4 forward;                   /* 0x20 */
    Vec4 pos;                       /* 0x30 */
} Matrix4;

typedef struct FLASH_EmitterConfig FLASH_EmitterConfig;
extern int D_L21_0028D134;
extern const FLASH_EmitterConfig D_L21_0028D138;
extern int rand(void);
extern float sqrtf(float x);
extern unsigned int Arena4_OnShameChallenge__Fv(void);
extern unsigned int Arena4_GetNumSnapshots__Fv(void);
extern int Arena4_SnapshotRachet__Fv(void);
extern int Arena4_EnemyIsToweled__FP4Moby(Moby *moby);
extern void Arena4CameraBottom_UpdatePoloroid__FUif(unsigned int index, float time);
extern void Arena4CameraBottom_PreDrawCallback__FP4Moby(Moby *moby);
extern void Arena4CameraBottom_UpdateFlashlight__FP4Moby(Moby *moby);
extern int Arena4CameraBottom_CanSeePlayer__FP4Moby(Moby *moby);
extern void Flashlight_Destroy__FP10Flashlight(Flashlight *light);
extern void Flashlight_SetColor__FP10FlashlightUi(Flashlight *light, unsigned int color);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(Vec4 *out, const Vec4 *from, const Vec4 *to, float angle);
typedef void (*PreDraw)(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, PreDraw callback, int stage);
extern void SCREENFLASH_Emit__FiPC19FLASH_EmitterConfig(int index, const FLASH_EmitterConfig *config);

static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Unit(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (square < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(square);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Squares the side and up axes to the forward axis. */
static __inline__ void FixBasis(Matrix4 *m)
{
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Unit(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

void Arena4CameraBottom_Update__FP4Mobyf(Moby *self, float dt)
{
    CameraConfig *config = self->params;
    CameraVars *vars = self->state;
    Matrix4 *mtx = (Matrix4 *)&self->mtx;
    VEC3 position;
    float limit;

    if (!Arena4_OnShameChallenge__Fv()) {
        self->flags |= 0x20;
        vars->unk_20 = 0;
        if (vars->light != 0) {
            Flashlight_Destroy__FP10Flashlight(vars->light);
            vars->light = 0;
        }
        return;
    }
    self->flags &= ~0x20;
    if (self->mode == 3) {
        Arena4CameraBottom_UpdatePoloroid__FUif(vars->picture, self->timer);
        self->timer += dt;
        if (self->timer > 2.0f) {
            MOBY_SetEnemyCanUpdate__Fb(1);
            self->timer = 0.0f;
            self->mode = 0;
            g_pActivePlayer.player->moby->flags &= ~0x800;
            g_pActivePlayer.player->moby->flags &= ~0x10;
            CONTROLLER_SetActiveContext__FUi(2);
            g_pActivePlayer.player->lockedPads = 0;
            if (Arena4_GetNumSnapshots__Fv() >= 3)
                Arena4_SnapshotRachet__Fv();
        }
        return;
    }
    self->timer += dt;
    if (self->timer >= config->period) {
        vars->turnsUp ^= 1;
        self->timer = 0.0f;
    }
    limit = self->mode == 0 ? config->limitIdle : config->limit;
    if (vars->turnsUp) {
        vars->angle += config->speed;
        if (vars->angle > limit)
            vars->angle = limit;
    } else {
        limit = -limit;
        vars->angle -= config->speed;
        if (vars->angle < limit)
            vars->angle = limit;
    }
    CopyVec3(&position, (VEC3 *)&mtx->pos);
    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&mtx->forward, &((Matrix4 *)&vars->top->mtx)->forward, &mtx->right, vars->angle);
    FixBasis(mtx);
    CopyVec3((VEC3 *)&mtx->pos, &position);
    Moby_UpdateObject(self);
    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, Arena4CameraBottom_PreDrawCallback__FP4Moby, 1);
    Arena4CameraBottom_UpdateFlashlight__FP4Moby(self);
    if (Arena4CameraBottom_CanSeePlayer__FP4Moby(self) && !Arena4_EnemyIsToweled__FP4Moby(g_pActivePlayer.player->moby)) {
        if (Arena4_SnapshotRachet__Fv()) {
            Flashlight_SetColor__FP10FlashlightUi(vars->light, 0xCC6666FF);
            SCREENFLASH_Emit__FiPC19FLASH_EmitterConfig(D_L21_0028D134, &D_L21_0028D138);
            MOBY_SetEnemyCanUpdate__Fb(0);
            self->timer = 0.0f;
            self->mode = 3;
            g_pActivePlayer.player->moby->flags |= 0x800;
            g_pActivePlayer.player->lockedPads = 0x40;
            CONTROLLER_SetActiveContext__FUi(0x200);
            if (Arena4_GetNumSnapshots__Fv() < 3)
                vars->picture = RandomBelow(3);
            else
                vars->picture = 3;
        }
    } else {
        Flashlight_SetColor__FP10FlashlightUi(vars->light, 0xCCCCCCCC);
    }
}
