/* RynoRocket_Update__FP4Mobyf -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a RYNO rocket towards its target; it damages what it hits, explodes
 * and is destroyed on a collision or after 30 frames.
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

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef int (*HitFn)(float amount, Moby *target, int type, int strength, const VEC4 *pos,
                     const VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct RynoRocketState {
    PLAYER *player;                 /* 0x00 */
    int unk_04;                     /* 0x04 */
    int level;                      /* 0x08 */
    VEC3 velocity;                  /* 0x0C */
    float speed;                    /* 0x18 */
} RynoRocketState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    RynoRocketState *state;         /* 0x58 */
    char pad_5C[0x14];
    float age;                      /* 0x70 */
};

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct RR_FullCollResult {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    VEC3 pos;                       /* 0x18 */
    char pad_24[0xC];
} RR_FullCollResult;

typedef struct SOUND_ASSET_HANDLE {
    int value;                      /* 0x00 */
} SOUND_ASSET_HANDLE;

extern DamageInfo g_weaponstats_damageInfo[];
extern SOUND_ASSET_HANDLE D_L03_003DAA80;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void RynoRocket_TrackTarget__FP4Mobyf(Moby *self, float dt);
extern int RynoRocket_MoveWithCollision__FP4MobyP17RR_FullCollResultP4VEC3fT0(
    Moby *self, RR_FullCollResult *result, VEC3 *velocity, float speed, Moby *ignore);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget,
                                                          Moby *moby, int result);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player,
    unsigned int gadget, int required, int any, int excluded, const VEC3 *from, unsigned char *hit);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a,
    float b, float c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void RynoRocket_Scale__FP4Moby(Moby *self);
extern void RynoRocket_DrawExhaust__FP4Moby(Moby *self);

static __inline__ void Set(VEC4 *d, float x, float y, float z, float w)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

static __inline__ void SetVector(VEC4 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = 0.0f;
}

/* Hits a target with the damage of a weapon table entry. */
static __inline__ int DispatchHit(Moby *target, int index, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    MobyType *type = target->type;
    const DamageInfo *info = &g_weaponstats_damageInfo[index];
    float amount;

    switch (info->mode) {
    case 2:
        amount = info->value * 0.5f;
        break;
    case 0:
    case 1:
    default:
        amount = info->value;
        break;
    }
    return type->hit(amount, target, info->type, info->strength, pos, dir, source);
}

void RynoRocket_Update__FP4Mobyf(Moby *self, float dt)
{
    RynoRocketState *state = self->state;

    self->age += 1.0f;
    if (self->age > 30.0f) {
        if (self->mode == 0)
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x20, &self->pos);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (self->mode == 0) {
        RR_FullCollResult result;

        RynoRocket_TrackTarget__FP4Mobyf(self, dt);
        if (RynoRocket_MoveWithCollision__FP4MobyP17RR_FullCollResultP4VEC3fT0(
                self, &result, &state->velocity, state->speed, state->player->moby)) {
            if (result.kind == 2) {
                VEC4 pos;
                VEC4 dir;
                Moby *hit;

                Set(&pos, result.pos.x, result.pos.y, result.pos.z, 1.0f);
                hit = result.moby;
                SetVector(&dir, &state->velocity);
                if (hit->type->hit != 0)
                    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(
                        state->player, 0xA, hit,
                        DispatchHit(hit, state->level + 0xAE, &pos, &dir, self));
            }
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x20, &self->pos);
            WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
                &self->pos, 1.0f, state->level + 0xB2, self, state->player, 0xA, 0x129, 0x101, 0x36, 0, 0);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L03_003DAA80, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }
    RynoRocket_Scale__FP4Moby(self);
    RynoRocket_DrawExhaust__FP4Moby(self);
}
