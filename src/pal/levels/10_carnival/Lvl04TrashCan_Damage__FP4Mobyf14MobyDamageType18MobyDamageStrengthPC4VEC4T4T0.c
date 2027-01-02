/* Lvl04TrashCan_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 992 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reacts to a hit on a trash can: throws out some trash and either wobbles the can or,
 * when the hit has no attacker or comes from one of category 1, breaks it into shrapnel.
 * The scaled direction worked out for each piece of trash is not used, as in the retail.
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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

struct Moby;
struct SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct TrashCanState {
    unsigned short handle; /* 0x00 */
    unsigned char kind; /* 0x02 */
    unsigned char grid; /* 0x03 */
    struct Moby *owner; /* 0x04 */
    MATRIX4 start; /* 0x08 */
    VEC3 axis; /* 0x48 */
    float angle; /* 0x54 */
    float rate; /* 0x58 */
    float swing; /* 0x5C */
} TrashCanState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x1];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    TrashCanState *state; /* 0x58 */
    char pad_5C[0x8];
    int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct ShrapnelModel {
    char pad_00[0x34];
} ShrapnelModel;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    ShrapnelModel *models; /* 0x20 */
    char pad_24[0x4];
    int count; /* 0x28 */
} LWSHRAPNEL_Group;

typedef struct AudioEventConfig {
    float field_00; /* 0x00 */
    float field_04; /* 0x04 */
    float field_08; /* 0x08 */
    float field_0C; /* 0x0C */
    unsigned int field_10; /* 0x10 */
    unsigned char field_14; /* 0x14 */
} AudioEventConfig;

/* Maps a value of rand() to a range. */
#define BETWEEN(seed, low, high) ((seed) * (((high) - (low)) * (1.0f / 2147483648.0f)) + (low))

extern Moby *D_L10_0026E69C;
extern LWSHRAPNEL_Group D_L10_003B61B0;
extern struct SOUND_ASSET_HANDLE D_L10_003B2DA8;
extern const AudioEventConfig D_L10_002AEF50;
extern const VEC3 D_L10_002AEF68;

extern int rand(void);
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float radius);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const void *geom);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float distance, unsigned char channel, int loop);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int id, int flag);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *out, const VEC3 *axis, float cosine, float turn);
extern Moby *Lvl04Trash_Spawn__FP4MobyPC4VEC3T1f(Moby *moby, const VEC3 *pos, const VEC3 *direction, float distance);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ int RandInt(int count)
{
    return rand() % count;
}

static __inline__ float PieceRadius(const LWSHRAPNEL_Group *group, int i)
{
    return LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&group->models[i], 0)->w;
}

static __inline__ int Count(const LWSHRAPNEL_Group *group)
{
    return group->count;
}

static __inline__ void CreateAudioEvent(const VEC3 *pos, const AudioEventConfig *config)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->field_00, config->field_04, config->field_08, config->field_0C, pos, config->field_10, config->field_14);
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void StartWobble(TrashCanState *state, float time)
{
    state->swing = 1.0f;
    state->rate = time / 25.0f;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void BreakApart(const Moby *moby)
{
    const VEC3 *pieces[16];
    int i;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L10_003B61B0, moby, pieces);
    for (i = 0; i < Count(&D_L10_003B61B0); i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(piece, PieceRadius(&D_L10_003B61B0, i));
        }
    }
}

int Lvl04TrashCan_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker)
{
    TrashCanState *state = self->state;
    int broken = 0;

    D_L10_0026E69C = self;
    if (attacker == 0 || attacker->type->category == 1) {
        BREAKABLE_EmitSmokeCenter__FPC4VEC3f((const VEC3 *)&self->matrix.pos, 0.5f);
        broken = 1;
        BreakApart(self);
    }

    self->timer = rand() * (1.0f / 2147483648.0f) + 1.0f;
    state->angle = 0.0f;
    StartWobble(state, self->timer);
    if (direction != 0) {
        Set(&state->axis, -direction->z, 0.0f, direction->x);
    } else if (attacker != 0) {
        Set(&state->axis, -attacker->matrix.forward.z, 0.0f, attacker->matrix.forward.x);
    } else {
        Copy(&state->axis, &state->start.right);
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L10_003B2DA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    CreateAudioEvent((const VEC3 *)&self->matrix.pos, &D_L10_002AEF50);
    {
        VEC3 pos;
        VEC3 throwDirection;
        VEC3 velocity;
        unsigned int count;
        unsigned int i;
        float seed;

        count = RandInt(4) + 2;
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L10_002AEF68);
        seed = rand();
        for (i = 0; i < count; i++) {
            float speedSeed = rand();
            float turnSeed = rand();
            float cosine = BETWEEN(seed, 0.15f, 1.0f);
            float speed = BETWEEN(speedSeed, 0.2f, 0.3f);
            float turn = BETWEEN(turnSeed, -3.14159274f, 3.14159274f);

            seed = turnSeed;
            MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&throwDirection, (const VEC3 *)&self->matrix.up, cosine, turn);
            Scale(&velocity, &throwDirection, speed);
            Lvl04Trash_Spawn__FP4MobyPC4VEC3T1f(self, &pos, &throwDirection, 0.5f);
        }
    }

    if (broken) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 3;
    }
    self->mode = 1;
    self->flags &= ~0x10;
    return 0;
}
