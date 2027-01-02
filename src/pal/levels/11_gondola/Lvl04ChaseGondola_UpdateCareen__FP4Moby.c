/* Lvl04ChaseGondola_UpdateCareen__FP4Moby -- 1936 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a falling gondola, tilts it, emits its effects and carries the player along;
 * after a while the gondola breaks into pieces and is destroyed.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct GondolaState {
    WorldGridTransientLink link;    /* 0x00 */
    Moby *unk_18;                   /* 0x18 */
    struct Curve *curve;            /* 0x1C */
    char pad_20[0xC];
    float speed;                    /* 0x2C */
    float effectTimer;              /* 0x30 */
    char pad_34[0x4];
    VEC3 velocity;                  /* 0x38 */
    VEC3 riderVelocity;             /* 0x44 */
    char pad_50[0xC];
    VEC4 careenDirection;           /* 0x5C */
    unsigned char effectOn;         /* 0x6C */
    char pad_6D[0x3];
    int careenSound;                /* 0x70 */
    int moveSound;                  /* 0x74 */
} GondolaState;

typedef struct PLAYER {
    char pad_000[0x22C];
    Moby *groundMoby;               /* 0x22C */
    Moby *lastGroundMoby;           /* 0x230 */
    char pad_234[0x94];
    VEC3 velocity;                  /* 0x2C8 */
    char pad_2D4[0xD4];
    VEC3 unk_3A8;                   /* 0x3A8 */
} PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyForm {
    char pad_00[0x34];
} MobyForm;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    const MobyForm *forms;          /* 0x20 */
    char pad_24[0x4];
    int numForms;                   /* 0x28 */
} LWSHRAPNEL_Group;

typedef struct Confetti_ConeEmitter {
    VEC3 pos;                       /* 0x00 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    VEC3 direction;                 /* 0x14 */
    float cosAngle;                 /* 0x20 */
    const struct Confetti_EmitterConfig *config;    /* 0x24 */
    const unsigned int *colors;     /* 0x28 */
    int numColors;                  /* 0x2C */
} Confetti_ConeEmitter;

typedef struct ConfettiSource {
    VEC3 pos;                       /* 0x00 */
    VEC3 direction;                 /* 0x0C */
} ConfettiSource;

typedef struct ConfettiColors {
    unsigned int colors[3];         /* 0x00 */
} ConfettiColors;

extern const VEC3 G_UpVector;
extern PLAYER *g_pActivePlayer;
typedef struct SoundHandle {
    int value;                      /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern void MOBY_StopSound__FUi(unsigned int handle);
extern const VEC3 D_L11_002C5F58[7];
extern const ConfettiColors D_L11_002C5FE0[4];
extern const ConfettiSource D_L11_002C6010[4];
extern const struct Confetti_EmitterConfig D_L11_00285280;
extern int D_L11_0028527C;
extern const SOUND_ASSET_HANDLE D_L11_003CA130;
extern const SOUND_ASSET_HANDLE D_L11_003CA138;
extern LWSHRAPNEL_Group D_L11_003CC618;

extern float sqrtf(float x);
extern float cosf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);
extern void Lvl04ChaseGondola_GetRandPosOnGondolaSurface__FP4MobyP4VEC3(Moby *self, VEC3 *pos);
extern void Lvl04ChaseGondola_Moved__FP4Moby(Moby *self);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const void *pos);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC4 *pos, float a, float b, float c, float d, float e, float f);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float b, unsigned char c, int d);
extern int MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, const VEC3 *offset, float volume, float pitch, int a, float b, int c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC4 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **pieces);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const MobyForm *form, const struct ApeGeomDef *geom);
extern void EmitParticles__FiPC20Confetti_ConeEmitteriff(int id, const Confetti_ConeEmitter *emitter, int count, float a, float b);
extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *player);

extern int rand(void);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * 4.65661287e-10f * range + min;
}

static __inline__ int RandIndex(int count)
{
    return rand() % count;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

void Lvl04ChaseGondola_UpdateCareen__FP4Moby(Moby *self)
{
    GondolaState *state = self->state;
    PLAYER *player;
    VEC3 pos;

    AddTo((VEC3 *)&self->matrix.pos, &state->velocity);
    AddScaled(&state->velocity, (const VEC3 *)&self->matrix.forward, self->timer * 0.0002f);
    AddScaled(&state->velocity, &G_UpVector, self->timer * -1.5e-05f);
    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(
        &self->matrix.forward, &self->matrix.forward, &state->careenDirection, 0.004f);
    BuildBasis(&self->matrix, &G_UpVector);

    if (RandIndex(6) == 0) {
        Lvl04ChaseGondola_GetRandPosOnGondolaSurface__FP4MobyP4VEC3(self, &pos);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3((rand() & 1) ? 21 : 22, &pos);
        CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&self->matrix.pos, 0.0f, 100.0f, 0.0f, 15.0f, 20.0f, 0.35f);
    }
    if (RandIndex(6) == 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L11_002C5F58[RandIndex(7)]);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(30, &pos);
    }

    state->effectTimer -= 1.0f / 25.0f;
    if (state->effectTimer <= 0.0f) {
        if (state->effectOn) {
            state->effectTimer = RandRange(0.1f, 0.15f);
            state->effectOn = 0;
            if (state->careenSound != G_invalidSoundHandle.value) {
                MOBY_StopSound__FUi(state->careenSound);
                state->careenSound = G_invalidSoundHandle.value;
            }
        } else {
            state->effectTimer = RandRange(0.1f, 0.15f);
            state->effectOn = 1;
            MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(
                self, &D_L11_003CA138, &D_L11_002C5F58[3], 1.0f, 1.0f, 1, 1.0f, 0);
        }
    }

    self->timer += 1.0f;
    if (self->timer > 110.0f) {
        const VEC3 *pieces[16];
        Confetti_ConeEmitter emitter;
        int i;
        unsigned int j;

        BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->matrix.pos, 0.5f);
        LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L11_003CC618, self, pieces);
        for (i = 0; i < D_L11_003CC618.numForms; i++) {
            const VEC3 *piece = pieces[i];

            if (piece != 0) {
                BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                    piece,
                    LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L11_003CC618.forms[i], 0)->w);
            }
        }
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(39, &self->matrix.pos);
        for (j = 0; j < 4; j++) {
            int source = RandIndex(4);

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&emitter.pos, &self->matrix, &D_L11_002C6010[source].pos);
            emitter.unk_0C = 0.0f;
            emitter.unk_10 = 0.0f;
            Copy3(&emitter.direction, &D_L11_002C6010[source].direction);
            emitter.cosAngle = cosf(1.57079637f);
            emitter.config = &D_L11_00285280;
            emitter.colors = D_L11_002C5FE0[RandIndex(4)].colors;
            emitter.numColors = 3;
            EmitParticles__FiPC20Confetti_ConeEmitteriff(D_L11_0028527C, &emitter, 25, 0.0f, 0.0f);
        }
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA130, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    player = g_pActivePlayer;
    if (CLANK_IsOnGround__FP6PLAYER(player) && player->groundMoby == self) {
        Copy3(&state->riderVelocity, &state->velocity);
    }
    if ((state->curve != 0 || CLANK_IsOnGround__FP6PLAYER(player)) && player->lastGroundMoby == self) {
        AddTo(&player->velocity, &state->riderVelocity);
        AddTo(&player->unk_3A8, &state->riderVelocity);
    }
    Lvl04ChaseGondola_Moved__FP4Moby(self);
}
