/* ArenaSteamyAcid_Update__FP4Mobyf -- 1736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one pour of steamy acid: waits, starts the stream, then on impact plays the sounds,
 * spawns the splash and the acid pools around it (larger ones in a mega sludge round), and
 * finally removes the acid. As in the retail code, the vertex buffer and the camera flag
 * are fetched at the start and never used. The ordinary splash goes through the same scaling
 * as the large one, with a size of 1. The random height scales the acid itself, not the pool.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SteamyAcidState {
    int pourTime;                   /* 0x00 */
    int lifeTime;                   /* 0x04 */
    int splashTime;                 /* 0x08 */
    int delay;                      /* 0x0C */
    VEC3 pos;                       /* 0x10 */
    float scroll[3];                /* 0x1C */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int colorConfig;                /* 0x30 */
    float unk_34;                   /* 0x34 */
    unsigned int sound;             /* 0x38 */
} SteamyAcidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x7];
    unsigned char color;            /* 0x47 */
    char pad_48[0x10];
    SteamyAcidState *state;         /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float lifeTime;                 /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct AcidFoodSplashConfig {
    char pad_00[0x10];
} AcidFoodSplashConfig;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE D_L09_003D5D28[2];
extern const AcidFoodSplashConfig D_L09_002933E8[];
extern const AcidFoodSplashConfig g_aSteamyAcid_splashConfig[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void *DRAW_GetVertexBuffer__Fv(void);
extern int Arena2Controller_OnMegaSludgeRound__Fv(void);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float distance, unsigned char channel, int loop);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int uid, const MATRIX4 *matrix, int flags);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(MATRIX4 *matrix, const AcidFoodSplashConfig *config);
extern void ArenaSteamyAcid_DoPourStart__FP4Moby(Moby *self);
extern void ArenaSteamyAcid_DoPour__FP4Moby(Moby *self);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float s)
{
    Scale(&m->right, s);
    Scale(&m->up, s);
    Scale(&m->forward, s);
}

static __inline__ void SpawnSplash(const Moby *self, const SteamyAcidState *state, const AcidFoodSplashConfig *configs, float size)
{
    MATRIX4 matrix;

    CopyMatrix(&matrix, &self->matrix);
    ScaleMatrix(&matrix, size);
    AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(&matrix, &configs[state->colorConfig]);
}

/* Moves a pool to a random place on a circle, slightly above the floor. */
static __inline__ void PlacePool(Moby *pool, float size, float height)
{
    VEC3 offset;
    float angle = rand() * 4.656613e-10f * 2.0f * 3.14159274f;

    offset.x = cosf(angle);
    offset.z = sinf(angle);
    offset.y = 0.0f;
    AddScaled(&pool->matrix.pos, &offset, size * 0.75f);
    AddScaled(&pool->matrix.pos, &G_UpVector, height * 0.1f);
}

void ArenaSteamyAcid_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    SteamyAcidState *state = self->state;
    void *vert = DRAW_GetVertexBuffer__Fv();
    const MATRIX4 *camera = GetCameraMatrix() ? GetCameraMatrix() : &g_identityMatrix;

    if (state->delay != 0) {
        state->delay--;
        return;
    }
    if (--state->splashTime == 0) {
        float height;
        float size;
        unsigned int count;
        unsigned int i;
        Moby *pool;

        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D5D28[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D5D28[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        height = 1.0f;
        size = height;
        if (Arena2Controller_OnMegaSludgeRound__Fv()) {
            size = 2.5f;
            height = 0.65f;
            SpawnSplash(self, state, D_L09_002933E8, size);
        } else {
            SpawnSplash(self, state, g_aSteamyAcid_splashConfig, size);
        }

        count = rand() % 3 + 1;
        pool = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x819E1DA4, 0x819E1DA4, &self->matrix, 0);
        if (pool != 0) {
            float scale;

            pool->lifeTime = state->lifeTime;
            scale = RandomRange(2.0f, 2.24f) * size;
            Scale(&pool->matrix.forward, scale);
            Scale(&pool->matrix.right, scale);
            Scale(&self->matrix.up, RandomRange(1.1f, 1.35f) * size);
            pool->color = state->colorConfig;
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }

        for (i = 0; i < count; i++) {
            pool = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x819E1DA4, 0x819E1DA4, &self->matrix, 0);
            if (pool != 0) {
                float scale;

                pool->lifeTime = state->lifeTime;
                PlacePool(pool, size, height);
                scale = RandomRange(0.75f, 1.05f) * size;
                Scale(&pool->matrix.forward, scale);
                Scale(&pool->matrix.right, scale);
                Scale(&self->matrix.up, RandomRange(0.85f, 0.95f) * height);
                pool->color = state->colorConfig;
            }
        }
    } else if (state->splashTime >= 0.0f) {
        ArenaSteamyAcid_DoPourStart__FP4Moby(self);
    }

    if (state->pourTime != 0) {
        state->pourTime--;
        ArenaSteamyAcid_DoPour__FP4Moby(self);
    }
    if (state->lifeTime != 0) {
        state->lifeTime--;
    } else {
        MOBY_StopSound__FUi(state->sound);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
