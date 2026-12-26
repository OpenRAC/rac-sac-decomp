/* HoloKnuckles_DamagePostAnim__FP4MobyPP4MobyPUi -- 1144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the hologram's punches hurt what they touch: every enemy near the fist that this
 * punch has not hit yet takes damage, with sparks and a sound, and earns the gadget
 * experience. The first hit of a punch uses up some of the gadget's charge.
 * As in the retail code, the damage callback of an enemy is tested twice, and the fourth component
 * of the direction is cleared but never read.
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

struct Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir,
        struct Moby *source);               /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    float pad_0C;
    VEC3 up;                                /* 0x10 */
    float pad_1C;
    VEC3 forward;                           /* 0x20 */
    float pad_2C;
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
    MobyType *type;                         /* 0x40 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                              /* 0x5C */
    int ammo;                               /* 0x60 */
} GadgetData;

typedef struct DamageInfo {
    int mode;                               /* 0x00 */
    float value;                            /* 0x04 */
    int type;                               /* 0x08 */
    int strength;                           /* 0x0C */
} DamageInfo;

typedef struct AudioEventParams {
    float loudness;                         /* 0x00 */
    float nearDist;                         /* 0x04 */
    float farDist;                          /* 0x08 */
    float duration;                         /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    unsigned char timed;                    /* 0x14 */
} AudioEventParams;

typedef struct SOUND_ASSET_HANDLE {
    int bank;
    int index;
} SOUND_ASSET_HANDLE;

typedef struct STREAK_Config STREAK_Config;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float innerRadius;                      /* 0x10 */
    const STREAK_Config *config;            /* 0x14 */
} STREAK_SphereEmitter;

extern PLAYER *g_pActivePlayer;
extern DamageInfo g_weaponstats_damageInfo[];
extern const AudioEventParams D_L01_002AC3F8;
extern const SOUND_ASSET_HANDLE D_L01_003ACEA8;
extern const SOUND_ASSET_HANDLE D_L01_003ACE98;
extern const int D_L01_0026BD60;
extern const STREAK_Config D_L01_002AC2F0;
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max,
    const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float loudness, float nearDist, float farDist,
    float duration, const VEC3 *pos, unsigned int flags, int timed);

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float range, unsigned char b, int c);

extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int bank, const STREAK_SphereEmitter *emitter, int count,
    float first, float step);

extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = 0.0f;
}

/* The vector at length one, or the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSq < 9.53674316e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSq);

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

static __inline__ void SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
}

static __inline__ void PlayEvent(const AudioEventParams *event, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(event->loudness, event->nearDist, event->farDist, event->duration, pos,
        event->flags, event->timed);
}

static __inline__ int Contains(Moby *const *list, const unsigned int *count, const Moby *moby)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < *count; i++) {
        if (list[i] == moby) {
            found = 1;
            break;
        }
    }
    return found;
}

static __inline__ int DamageMoby(Moby *target, int id, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    MobyType *type = target->type;
    const DamageInfo *info;
    float damage;

    if (type->damage == 0) {
        return -1;
    }
    info = &g_weaponstats_damageInfo[id];
    switch (info->mode) {
    case 2:
        damage = info->value * 0.5f;
        break;
    case 0:
    case 1:
    default:
        damage = info->value;
        break;
    }
    return type->damage(target, damage, info->type, info->strength, pos, dir, source);
}

static __inline__ int HitMoby(Moby *target, int id, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    VEC4 hitPos;
    VEC4 hitDir;

    SetVec4(&hitPos, pos, 1.0f);
    SetVec4(&hitDir, dir, 0.0f);
    return DamageMoby(target, id, &hitPos, &hitDir, source);
}

void HoloKnuckles_DamagePostAnim__FP4MobyPP4MobyPUi(Moby *self, Moby **mobys, unsigned int *numMobys)
{
    VEC3 fist;
    Moby *found[16];
    GadgetData *gadget = GADGET_GetData__FUi(14);
    PLAYER *player = g_pActivePlayer;
    int damageId;
    int count;
    int i;

    if (*numMobys == 16)
        return;
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &fist, 4, 1, 0);
    damageId = gadget->level + 0x119;
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &fist, 0.75f, 0x129,
        0x101, 0x36, 1);
    for (i = 0; i < count; i++) {
        Moby *enemy = found[i];
        VEC4 dir;
        int result;

        if (enemy == self || (player != 0 && enemy == player->moby))
            continue;
        if (enemy->type->damage == 0)
            continue;
        if (Contains(mobys, numMobys, enemy))
            continue;
        Subtract(&dir, &enemy->pos, &player->pos);
        NormalizeOr((VEC3 *)&dir, (VEC3 *)&dir, &enemy->forward);
        result = HitMoby(enemy, damageId, &player->pos, (VEC3 *)&dir, self);
        if (*numMobys == 0) {
            gadget->ammo--;
            PlayEvent(&D_L01_002AC3F8, &fist);
        }
        if (GADGET_IsTransformed__FUi(14))
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACEA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        else
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACE98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        mobys[(*numMobys)++] = enemy;
        {
            STREAK_SphereEmitter emitter;

            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(enemy, &emitter.center, 1, 1);
            emitter.radius = 0.0f;
            emitter.innerRadius = 0.0f;
            emitter.config = &D_L01_002AC2F0;
            EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L01_0026BD60, &emitter, 50, 0.0f, 0.0f);
        }
        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 14, enemy, result);
        if (*numMobys == 16)
            break;
    }
}
