/* FlamethrowerPen_DoCollision__FP4Moby -- 1500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps three rays from the nozzle of the flamethrower pen, turned twenty degrees apart. Every
 * object hit by them is damaged once, may show one of three hints when it dies, and starts to burn
 * when its type can burn.
 *
 * The retail code tests the damage function of the type twice, and it tests for the damage types 0 and
 * 1 although they give the same result as all others but 2.
 *
 * Without effect: Normalize() copies a vector that is too short to its output, and it is called
 * here with the same vector as input and output, so the compiler removes that copy. It only shows
 * in the registers of the three components, which stay occupied until behind the length test.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x60];
    void *flame;                        /* 0x60 */
} MobyForm;

typedef struct MobyType {
    char pad_00[0x10];
    MobyForm *form;                     /* 0x10 */
    char pad_14[0xC];
    int (*damage)(Moby *moby, int kind, int flags, const VEC4 *pos, const VEC4 *dir, Moby *source, float damage); /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                    /* 0x30 */
} MobyType;

struct Moby {
    VEC3 forward;                       /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                 /* 0x64 */
};

struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                         /* 0x260 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                        /* 0x00 */
    float unk_0C;
    Moby *moby;                         /* 0x10 */
    int type;                           /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct DamageInfo {
    int type;                           /* 0x00 */
    float damage;                       /* 0x04 */
    int kind;                           /* 0x08 */
    int flags;                          /* 0x0C */
} DamageInfo;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                          /* 0x5C */
} GadgetData;

typedef struct Help {
    const char *text;                   /* 0x00 */
    int id;                             /* 0x04 */
    unsigned int flags;                 /* 0x08 */
    unsigned char a;                    /* 0x0C */
    unsigned char b;                    /* 0x0D */
    char pad_0E[2];
} Help;

typedef struct MobyFlameConfig { float first; char pad_04[0x10]; } MobyFlameConfig;
typedef struct MobyFlameEffect { char pad_00[0x14]; } MobyFlameEffect;

extern PLAYER *g_pActivePlayer;
extern const DamageInfo g_weaponstats_damageInfo[];
extern const Help D_L01_002ABBE0[3];
extern const MobyFlameConfig D_L01_002ABD90[];
extern const MobyFlameEffect G_mobyFlameDefaultEffect;

extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit,
    CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore,
    unsigned int c, unsigned int d);
extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *self);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int gadget, PLAYER *player, int strength,
    int flag, const MobyFlameEffect *effect, const VEC3 *pos);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Writes the vector with a length of one unit and returns the length it had. A vector that is
 * too short is copied as it is. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = Dot(v, v);
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        Copy(out, v);
        return 0.0f;
    }
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    Set(out, scale * v->x, scale * v->y, scale * v->z);
    return length;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    Set(out, from->x + dir->x * distance, from->y + dir->y * distance, from->z + dir->z * distance);
}

static __inline__ void RotateY(VEC3 *out, const VEC3 *v, float sine, float cosine)
{
    Set(out, v->x * cosine + v->z * sine, v->y, v->z * cosine - v->x * sine);
}

static __inline__ void SineCosine(float angle, float *cosine, float *sine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    *sine = s;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static __inline__ void SetDirection(VEC4 *out, const VEC3 *v)
{
    out->w = 0.0f;
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ unsigned char FindBulletHit(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir,
                                              float length)
{
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(hit, info, from, dir,
        length, 0x129, 0x101, 0, 0, 0);
}

static __inline__ float GetDamage(const DamageInfo *info)
{
    switch (info->type) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static __inline__ int DamageMoby(Moby *moby, int damageId, const VEC4 *point, const VEC4 *dir, Moby *source)
{
    const DamageInfo *info;

    if (moby->type->damage == 0)
        return -1;
    info = &g_weaponstats_damageInfo[damageId];
    return moby->type->damage(moby, info->kind, info->flags, point, dir, source, GetDamage(info));
}

static __inline__ int DamageFrom(Moby *moby, int damageId, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    VEC4 point;
    VEC4 push;

    SetPoint(&point, pos);
    SetDirection(&push, dir);
    return DamageMoby(moby, damageId, &point, &push, source);
}

static __inline__ void SpawnFlame(Moby *target, const MobyFlameConfig *config, const DamageInfo *burn, PLAYER *owner,
                                  const VEC3 *pos)
{
    MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
        target, config, burn->damage, 0xF, owner, burn->flags, 1, &G_mobyFlameDefaultEffect, pos);
}

void FlamethrowerPen_DoCollision__FP4Moby(Moby *self)
{
    CollSurfaceInfo info;
    VEC3 forward;
    VEC3 dir;
    Moby *found[32];
    VEC3 from;
    float hit;
    float range;
    float cosine;
    float sine;
    int level;
    int damageId;
    int burnId;
    unsigned int count;
    int i;

    Copy(&forward, &self->forward);
    range = Normalize(&forward, &forward) * 1.5f;
    SineCosine(-0.34906587f, &cosine, &sine);
    RotateY(&dir, &forward, sine, cosine);
    SineCosine(0.34906587f, &cosine, &sine);
    level = GADGET_GetData__FUi(0xF)->level;
    damageId = level + 0xF0;
    burnId = level + 0xF8;
    count = 0;
    for (i = 0; i < 3; i++) {
        AddScaled(&from, &self->pos, &dir, 0.1f);
        if (FindBulletHit(&hit, &info, &from, &dir, range) && info.moby != g_pActivePlayer->moby && info.type == 2) {
            int known = 0;
            unsigned int j;

            for (j = 0; j < count; j++) {
                if (found[j] == info.moby) {
                    known = 1;
                    break;
                }
            }
            if (!known) {
                found[count++] = info.moby;
                if (!(info.moby->flags & 8) && info.moby->type != 0 && info.moby->type->damage != 0) {
                    int result = DamageFrom(info.moby, damageId, &self->pos, &dir, self);

                    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 0xF, info.moby,
                        result);
                    if (info.moby->type->id != 0x2BDAF2A0 && result == 3 && !HUDHELP_IsHelpShowing__Fv()
                        && rand() * (1.0f / 2147483648.0f) < 0.1f) {
                        const Help *help = &D_L01_002ABBE0[rand() % 3];

                        HUDHELP_showHelp__FPCciUibT3(help->text, help->id, help->flags, help->a != 0, help->b != 0);
                    }
                }
                if (info.moby->type != 0 && info.moby->type->form->flame != 0) {
                    const DamageInfo *burn = &g_weaponstats_damageInfo[burnId];
                    VEC3 pos;
                    PLAYER *owner;

                    PointAlong(&pos, &from, &dir, hit);
                    owner = MOBY_GetOwner__FPC4Moby(self);
                    SpawnFlame(info.moby, &D_L01_002ABD90[level], burn, owner, &pos);
                }
            }
        }
        RotateY(&dir, &dir, sine, cosine);
    }
}
