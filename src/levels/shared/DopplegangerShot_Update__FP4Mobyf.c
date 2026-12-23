/* DopplegangerShot_Update__FP4Mobyf -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a doppelganger shot: it flies along its up axis, and on a hit or
 * at the end of its life it damages the target, explodes and is removed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef int (*DamageFunc)(struct Moby *self, int kind, int flags, const VEC4 *point, const VEC3 *dir,
                          struct Moby *source, float damage);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;                      /* 0x20 */
} MobyType;

typedef struct ShotState {
    struct Moby *owner;                     /* 0x00 */
    char pad_04[0xCC];
    VEC3 tail;                              /* 0xD0 */
} ShotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    float unk_2C;
    VEC3 pos;                               /* 0x30 */
    float unk_3C;
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    ShotState *state;                       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float age;                              /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float unk_0C;
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct AttackData {
    float damage[2];                        /* 0x00, normal and replay */
    char pad_08[4];
    int flags;                              /* 0x0C */
    int kind;                               /* 0x10 */
} AttackData;

typedef struct AudioEventInfo {
    float params[4];                        /* 0x00 */
    unsigned int type;                      /* 0x10 */
    unsigned char flag;                     /* 0x14 */
} AudioEventInfo;

typedef struct SoundHandle {
    int id;
} SoundHandle;

extern int G_levelId;
extern SoundHandle D_L19_003BB528;
extern AudioEventInfo D_L19_002BA970;

extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern AttackData *ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int mobyType, unsigned int attackType, unsigned int index);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int type, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void DopplegangerShot_Draw__FP4Moby(Moby *self);

#define SHOT_SPEED 0.4f

static __inline__ void MoveAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ Moby *GetOwner(Moby *const *link)
{
    Moby *owner = 0;

    if ((*link)->flags & 1) {
        owner = (*link);
    }
    return owner;
}

void DopplegangerShot_Update__FP4Mobyf(Moby *self, float dt)
{
    ShotState *state = self->state;
    int expired = 1;
    Moby *ignore;
    CollSurfaceInfo info;
    float hit;
    float step;

    self->age += dt;
    if (!(self->age >= 2.0f)) {
        expired = 0;
    }
    hit = 0.0f;
    ignore = GetOwner(&state->owner);
    step = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * SHOT_SPEED;
    if (expired || MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit, &info, &self->pos, &self->up, SHOT_SPEED, 0x28, 0, ignore, 0, 0)) {
        VEC4 point;

        MoveAlong((VEC3 *)&point, &self->pos, &self->up, hit);
        point.w = 1.0f;
        if (!expired && info.type == 2 && info.moby->type->damage != 0) {
            AttackData *attack = ENEMYSTATS_GetAttackData__FUiUiUi(0xDFFC9975, 0x9DD4D72A, G_levelId);
            float damage = attack->damage[GLOBALVARS_IsInReplayMode__Fv()];

            info.moby->type->damage(info.moby, attack->kind, attack->flags, &point, &self->up, self, damage);
        }
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BB528, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x23, &self->pos);
        AudioEvent_Create__FffffPC4VEC3Uib(D_L19_002BA970.params[0], D_L19_002BA970.params[1], D_L19_002BA970.params[2], D_L19_002BA970.params[3], &self->pos, D_L19_002BA970.type, D_L19_002BA970.flag);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        MoveAlong(&self->pos, &self->pos, &self->up, step);
        MoveAlong(&state->tail, &self->pos, &self->up, -2.5f);
        DopplegangerShot_Draw__FP4Moby(self);
    }
}
