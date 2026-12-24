/* SecurityLaserController_Update__FP4Mobyf -- 1200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a security laser controller: its lasers glow while the player is in one of
 * its areas, and a player who touches one either raises the alarm or is hurt and
 * pushed back. It destroys itself when its generator, its enemy wave or its guard
 * no longer needs it, or once the alarm has sounded. On a hit the mode is read and
 * tested twice, and the height of the push, already zero, is set to zero again when
 * the push has no direction left.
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

typedef struct ApeObj {
    char pad_000[0x118];
    unsigned int drawFlags;         /* 0x118 */
} ApeObj;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    ApeObj *object;                  /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} PLAYER;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    void *trigger;                  /* 0x00 */
} TriggerLink;

typedef struct SecurityLaserControllerParams {
    TriggerLink areas[3];           /* 0x00 */
    MobyLink wave;                  /* 0x0C */
    MobyLink generator;             /* 0x10 */
    MobyLink lasers[11];            /* 0x14 */
    float damage;                   /* 0x40 */
    MobyLink guard;                 /* 0x44 */
} SecurityLaserControllerParams;

typedef struct SecurityLaserControllerState {
    int laserCount;                 /* 0x00 */
} SecurityLaserControllerState;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L01_003B0A98;

extern float sqrtf(float x);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void SecurityLaserController_SetEffectState__FP4Mobyb(Moby *self, int on);
extern int SecurityLaserStatic_Update__FP4MobyP4VEC3T1(Moby *laser, VEC4 *point, VEC4 *normal);
extern int SecurityLaserRotating_Update__FP4MobyP4VEC3T1(Moby *laser, VEC4 *point, VEC4 *normal);
extern int SecurityLaserOmni_Update__FP4MobyP4VEC3T1(Moby *laser, VEC4 *point, VEC4 *normal);
extern int SecurityLaserSwinging_Update__FP4MobyP4VEC3T1(Moby *laser, VEC4 *point, VEC4 *normal);
extern void CLANKSTEALTH_BreakStealth__Fv(void);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const void *point);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const void *pos, float volume, float pitch, int a, float b,
    float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source,
    int flag);

static __inline__ int GetMode(const Moby *moby)
{
    return moby->mode;
}

typedef struct Flag {
    unsigned char value;            /* 0x00 */
} Flag;

/* A wave is over once it has started and is no longer running. */
static __inline__ Flag IsWaveOver(const Moby *wave)
{
    Flag over;

    over.value = wave->mode != 0 && wave->mode != 4;
    return over;
}

/* Hands the moby's draw flags on to its drawn object. */
static __inline__ void UpdateObjectFlags(Moby *moby)
{
    unsigned short hidden = ~moby->drawFlags;
    ApeObj *object = moby->object;

    if (object != 0 && hidden != 0)
        object->drawFlags = hidden;
}

static __inline__ unsigned char NormalizeFlat(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367432e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x = scale * v->x;
    v->z = scale * v->z;
    return 1;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367432e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void SecurityLaserController_Update__FP4Mobyf(Moby *self, float dt)
{
    SecurityLaserControllerParams *params = self->params;
    SecurityLaserControllerState *state = self->state;
    const VEC4 *playerPos = &g_pActivePlayer->pos;
    int inside = 0;
    int i;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->areas[0].trigger, playerPos)
        || (params->areas[1].trigger != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->areas[1].trigger, playerPos))
        || (params->areas[2].trigger != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->areas[2].trigger, playerPos)))
        inside = 1;
    if (!inside) {
        if (self->phase == 1) {
            SecurityLaserController_SetEffectState__FP4Mobyb(self, 0);
            self->phase = 0;
        }
        return;
    }
    if (self->phase == 0) {
        SecurityLaserController_SetEffectState__FP4Mobyb(self, 1);
        self->phase = 1;
    }
    if (params->generator.moby != 0 && !(params->generator.moby->flags & 1)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (params->wave.moby != 0 && IsWaveOver(params->wave.moby).value) {
        params->wave.moby = 0;
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (self->mode == 0 && params->guard.moby != 0 && params->guard.moby->mode == 1) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    for (i = 0; i < state->laserCount; i++) {
        VEC4 point;
        VEC4 normal;
        int hit = 0;

        switch (params->lasers[i].moby->type->id) {
        case 0x9696221B:
            hit = SecurityLaserStatic_Update__FP4MobyP4VEC3T1(params->lasers[i].moby, &point, &normal);
            break;
        case 0x4641F14B:
            hit = SecurityLaserRotating_Update__FP4MobyP4VEC3T1(params->lasers[i].moby, &point, &normal);
            break;
        case 0xBD34CEAE:
            hit = SecurityLaserOmni_Update__FP4MobyP4VEC3T1(params->lasers[i].moby, &point, &normal);
            break;
        case 0xA16E5D99:
            hit = SecurityLaserSwinging_Update__FP4MobyP4VEC3T1(params->lasers[i].moby, &point, &normal);
            break;
        }
        UpdateObjectFlags(params->lasers[i].moby);
        if (hit) {
            VEC4 push;
            float along;

            if (self->mode == 0) {
                CLANKSTEALTH_BreakStealth__Fv();
                if (params->guard.moby != 0) {
                    Alert_SetAlerted__FP4MobyPC4VEC3(params->guard.moby, &point);
                    params->guard.moby->mode = 1;
                }
            }
            if (GetMode(self) == 0) {
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                    &D_L01_003B0A98, &point, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
            point.w = 1.0f;
            push.y = 0.0f;
            push.w = 0.0f;
            push.x = point.x - g_pActivePlayer->pos.x;
            push.z = point.z - g_pActivePlayer->pos.z;
            along = -(push.x * normal.x + push.z * normal.z);
            push.x += normal.x * along;
            push.z += normal.z * along;
            if (!NormalizeFlat(&push)) {
                push.x = -normal.z;
                push.y = 0.0f;
                push.z = normal.x;
                Normalize(&push);
            } else {
                push.x = -push.x;
                push.z = -push.z;
            }
            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                params->damage, 0x12, 1, &point, &push, params->lasers[i].moby, 0);
        }
    }
}
