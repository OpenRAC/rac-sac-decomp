/* SuckCannonCometShared_Update__FP4Mobyf -- 2704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a suck cannon comet for one frame.  The flight path is sampled in
 * short steps; on a hit the comet damages what it touched and either bounces
 * on or is destroyed, otherwise its matrix spins around its axis and it
 * advances.  The comet also grows until it reaches its full scale and
 * explodes on its own after 30 frames.
 */

typedef struct Moby Moby;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4 __attribute__((aligned(16)));

typedef struct {
    VEC4 right;
    VEC4 forward;
    VEC4 up;
    VEC4 pos;
} MATRIX4;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, const VEC3 *pos, const VEC4 *dir, Moby *source);

typedef struct {
    char pad_00[0x28];
    float radius;               /* 0x28 */
    char pad_2C[0x8];
} MobyForm;

typedef struct {
    char pad_00[0x4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x18];
    HitFn hit;                  /* 0x20 */
    char pad_24[0x24];
    unsigned char formCount;    /* 0x48 */
} MobyType;

typedef struct {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct {
    PLAYER *player;             /* 0x00 */
    Moby *owner;                /* 0x04 */
    float scale;                /* 0x08 */
    float fullScale;            /* 0x0C */
    VEC3 dir;                   /* 0x10 */
    float speed;                /* 0x1C */
    VEC3 axis;                  /* 0x20 */
    float spin;                 /* 0x2C */
    Moby *ignored[3];           /* 0x30 */
    unsigned int level;         /* 0x3C */
    unsigned char ghostFrames;  /* 0x40 */
    unsigned char age;          /* 0x41 */
    unsigned char canBounce;    /* 0x42 */
    unsigned char bounces;      /* 0x43 */
} CometVars;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    float field_3C;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    CometVars *vars;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
    int kind;                   /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct {
    int mode;                   /* 0x00 */
    float value;                /* 0x04 */
    int a;                      /* 0x08 */
    int b;                      /* 0x0C */
} DamageInfo;

typedef struct {
    int id[4];
} SoundHandle;

typedef struct {
    SoundHandle handles[5];
} SoundTable;

extern SoundTable g_globalSoundHandle;
extern DamageInfo g_weaponstats_damageInfo[];

extern float sqrtf(float x);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(float *t, VEC3 *hitPos, CollSurfaceInfo *info, const VEC3 *pos, float radius, int flags, int ignoreFlags, Moby *ignore);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(const VEC3 *pos, float radius, int damageId, Moby *source, PLAYER *player, unsigned int gadget, int formFlags, int typeFlags, int ignoreFlags, const VEC3 *dir, unsigned char *killed);
extern void SuckCannonCometShared_BounceComet__FP4Moby(Moby *moby);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float len = sqrtf(lenSq);
        float s = length / len;

        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

static __inline__ void Normalize(VEC4 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float s = 1.0f / sqrtf(lenSq);

        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

static __inline__ int DamageMoby(Moby *target, int damageId, const VEC3 *pos, const VEC4 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *p;
    float f;

    type = target->type;
    if (type->hit == 0)
        return -1;
    p = &g_weaponstats_damageInfo[damageId];
    switch (p->mode) {
    case 0:
    case 1:
        f = p->value;
        break;
    case 2:
        f = p->value * 0.5f;
        break;
    default:
        f = p->value;
        break;
    }
    return type->hit(f, target, p->a, p->b, pos, dir, source);
}

static __inline__ const SoundHandle *GlobalSound(const SoundTable *table, int index)
{
    return &table->handles[index];
}

void SuckCannonCometShared_Update__FP4Mobyf(Moby *moby, float dt)
{
    CollSurfaceInfo info;
    VEC3 hitPos;
    VEC3 next;
    VEC3 targetPos;
    VEC4 dir;
    MATRIX4 spin;
    float hitTime;
    CometVars *vars = moby->vars;
    float radius;
    int steps;
    int i;
    int result;

    vars->age++;
    if (vars->age < 2)
        return;

    moby->timer += 1.0f;
    if (moby->timer > 30.0f) {
        if (vars->level >= 3)
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(6, &moby->pos);
        else
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &moby->pos);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GlobalSound(&g_globalSoundHandle, 4), &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }

    radius = 0.5f;
    if (moby->type->formCount != 0) {
        radius = moby->type->forms[moby->form].radius;
        AddScaled(&moby->pos, &moby->pos, (VEC3 *)&moby->forward, radius * vars->scale);
    }

    if (vars->ghostFrames != 0)
        vars->ghostFrames--;

    steps = (int)(vars->speed / 0.2f + 1.0f);
    if (vars->ghostFrames == 0) {
        for (i = 0; i < steps; i++) {
            float t = (float)(i + 1) * vars->speed / (float)steps;

            AddScaled(&next, &moby->pos, &vars->dir, t);
            if (MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(&hitTime, &hitPos, &info, &next, 0.2f, 0x68, 0, 0)) {
                if (info.kind == 2 && (info.moby == vars->player->moby || info.moby == vars->owner))
                    continue;

                if (info.kind == 2 && info.moby->type->hit != 0) {
                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(info.moby, &targetPos, 0, 0);
                    if (vars->level >= 3 && vars->bounces == 0) {
                        WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(&moby->pos, 1.5f, vars->level + 0xC7, moby, vars->player, 0x14, 0x129, 0x101, 0x36, 0, 0);
                        CopyVec3((VEC3 *)&dir, &vars->dir);
                        dir.w = 1.0f;
                        result = DamageMoby(info.moby, vars->level + 0xB7, &moby->pos, &dir, moby);
                        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(vars->player, 0x14, info.moby, result);
                        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(6, &targetPos);
                        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GlobalSound(&g_globalSoundHandle, 4), &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    } else {
                        CopyVec3((VEC3 *)&dir, &vars->dir);
                        dir.w = 1.0f;
                        result = DamageMoby(info.moby, vars->bounces != 0 ? vars->level + 0xBF : vars->level + 0xB7, &moby->pos, &dir, moby);
                        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(vars->player, 0x14, info.moby, result);
                        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &targetPos);
                        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GlobalSound(&g_globalSoundHandle, 4), &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    }
                } else if (vars->level >= 3 && vars->bounces == 0) {
                    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(&moby->pos, 1.5f, vars->level + 0xC7, moby, vars->player, 0x14, 0x129, 0x101, 0x36, 0, 0);
                    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(6, &moby->pos);
                    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GlobalSound(&g_globalSoundHandle, 4), &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                } else {
                    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &moby->pos);
                    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GlobalSound(&g_globalSoundHandle, 4), &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                }

                if (vars->canBounce != 0 && vars->bounces < 3) {
                    SuckCannonCometShared_BounceComet__FP4Moby(moby);
                    vars->bounces++;
                    goto grow;
                }
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                return;
            }
        }
    } else {
        AddScaled(&next, &moby->pos, &vars->dir, vars->speed);
    }

    VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&spin, &vars->axis, vars->spin);
    Normalize(&moby->up);
    Cross(&moby->right, &moby->forward, &moby->up);
    moby->right.w = 0.0f;
    Normalize(&moby->right);
    Cross(&moby->forward, &moby->up, &moby->right);
    moby->forward.w = 0.0f;
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1((MATRIX4 *)moby, (MATRIX4 *)moby, &spin);
    CopyVec3(&moby->pos, &next);

grow:
    if (vars->scale < vars->fullScale) {
        vars->scale += 0.8f;
        if (vars->scale > vars->fullScale)
            vars->scale = vars->fullScale;
    }
    SetLength(&moby->up, vars->scale);
    SetLength(&moby->forward, vars->scale);
    SetLength(&moby->right, vars->scale);

    if (moby->type->formCount != 0)
        AddScaled(&moby->pos, &moby->pos, (VEC3 *)&moby->forward, radius * -vars->scale);
}
