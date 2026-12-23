/* PostAnimCallback__5PunchP4Moby -- 1064 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the fist of the punching player once the animation is posed and damages
 * what it touches, with the attack statistics of the character or of the player.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x1C];
    unsigned int nameHash;          /* 0x5C */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct AudioEventParams {
    int field_00;                   /* 0x00 */
} AudioEventParams;

typedef struct PunchConfig {
    char pad_00[0x30];
    float hitStart;                 /* 0x30 */
    float hitEnd;                   /* 0x34 */
    float damageScale;              /* 0x38 */
    float radius;                   /* 0x3C */
    VEC3 offset;                    /* 0x40 */
    unsigned char hasOffset;        /* 0x4C */
    char pad_4D[3];
    unsigned int bone;              /* 0x50 */
    int strength;                   /* 0x54 */
    char pad_58[0x10];
    unsigned char hasSound;         /* 0x68 */
    char pad_69[3];
    AudioEventParams sound;         /* 0x6C */
} PunchConfig;

typedef struct PunchData {
    Moby *target;                   /* 0x00 */
    Moby *hits[8];                  /* 0x04 */
    int numHits;                    /* 0x24 */
} PunchData;

typedef struct StateMachine {
    char pad_00[0x0C];
    PunchData *data;                /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    const PunchConfig *config;      /* 0x0C */
} State;

extern int G_levelId;

extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC4 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC319HintOrthonormalEnum(VEC4 *out, const MATRIX4 *m, const VEC4 *v, int hint);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern float PLAYER_GetBaseMeleeDamage__FP6PLAYER(PLAYER *player);
extern void Punch_Damage__FP6PLAYERPC4VEC4PP4MobyPiff18MobyDamageStrengthPC16AudioEventParams(
    PLAYER *player, const VEC4 *pos, Moby **hits, int *numHits, float damage, float radius,
    int strength, const AudioEventParams *sound);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Makes the axes of a matrix perpendicular again, keeping its forward axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void PostAnimCallback__5PunchP4Moby(State *self, Moby *moby)
{
    PunchData *data = self->machine->data;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(self->machine->player->moby);

    if (data->numHits < 8 && time >= self->config->hitStart && time <= self->config->hitEnd) {
        VEC4 pos;
        PLAYER *player;

        pos.w = 1.0f;
        /* The fist: a point near the bone, or the bone itself. */
        {
            if (self->config->hasOffset) {
                MATRIX4 bone;

                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, self->config->bone, 1, 0);
                Orthonormalize(&bone);
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &bone, &self->config->offset);
            } else {
                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, self->config->bone, 1, 0);
            }
        }
        /* Lifts the point so that the sphere stays above the feet of the player. */
        {
            VEC4 local;

            VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC319HintOrthonormalEnum(&local, &moby->matrix, &pos, 0);
            if (local.y < self->config->radius) {
                AddScaled(&pos, &pos, &moby->matrix.up, self->config->radius - local.y + 0.01f);
            }
        }
        player = self->machine->player;
        if (player != 0 && player->moby != 0 && player->moby->nameHash == 0x8D506644) {
            float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(
                0x8D506644, 0x8A1A2C08, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

            Punch_Damage__FP6PLAYERPC4VEC4PP4MobyPiff18MobyDamageStrengthPC16AudioEventParams(
                player, &pos, data->hits, &data->numHits, damage, self->config->radius,
                ENEMYSTATS_GetAttackStrength__FUiUiUib(
                    0x8D506644, 0x8A1A2C08, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                0);
        } else {
            const AudioEventParams *sound = self->config->hasSound ? &self->config->sound : 0;
            float damage = PLAYER_GetBaseMeleeDamage__FP6PLAYER(player) * self->config->damageScale;

            Punch_Damage__FP6PLAYERPC4VEC4PP4MobyPiff18MobyDamageStrengthPC16AudioEventParams(
                player, &pos, data->hits, &data->numHits, damage, self->config->radius,
                self->config->strength, sound);
        }
    }
}
