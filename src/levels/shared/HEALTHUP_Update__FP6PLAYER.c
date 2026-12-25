/* HEALTHUP_Update__FP6PLAYER -- 1720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the health-up effect: a charge above the player, then a shot towards the
 * camera, then a burst of sparks that lasts until the timer runs out.
 * The camera flag is tested again when the matrix is fetched after its null
 * test, and the spark loop makes a single pass, both as in the retail code.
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
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct GadgetState {
    char pad_00[0x44];
    int unk_44;                 /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 up;                    /* 0x020 */
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x574 - 0x3C];
    GadgetState *gadgets;       /* 0x574 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

typedef struct HEALTHUP_State {
    int phase;                  /* 0x00 */
    float introTime;            /* 0x04 */
    float moveTime;             /* 0x08 */
    float sparkTime;            /* 0x0C */
    unsigned char unk_10;       /* 0x10 */
} HEALTHUP_State;

typedef struct HEALTHUP_FX HEALTHUP_FX;

typedef struct SparkData {
    char pad_00[0x34];
    float offsetX;              /* 0x34 */
    float offsetZ;              /* 0x38 */
} SparkData;

typedef struct Particle {
    void (*update)(struct Particle *self); /* 0x00 */
    char pad_04[0x24 - 0x4];
    SparkData data;             /* 0x24 */
} Particle;

extern HEALTHUP_State g_Healthup;
extern HEALTHUP_FX g_healthup_fx;
extern const VEC3 g_healthup_fx_ofs_ratchet;
extern const VEC3 D_L01_0027DE28;
extern PlayerRef g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern int rand(void);
extern float sqrtf(float x);
extern void HEALTHUP_Effect__FP4VEC4P4VEC3fP11HEALTHUP_FX(VEC4 *pos, VEC3 *up, float size, HEALTHUP_FX *fx);
extern void HEALTHUP_SparkSprite_Update__FP8Particle(Particle *particle);
extern Particle *SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(unsigned int type,
    const VEC4 *pos, const VEC4 *velocity, float life, float spin, float width, float height, float growth, float drag,
    unsigned int color, float alpha, int blend, unsigned int texture, int a, int b, int c, int d);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Add4(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return;
    }
    scale = length / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float LerpValue(const float *a, const float *b, const float *t)
{
    return (*b - *a) * *t + *a;
}

static __inline__ void Lerp(VEC4 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = LerpValue(&a->x, &b->x, &t);
    out->y = LerpValue(&a->y, &b->y, &t);
    out->z = LerpValue(&a->z, &b->z, &t);
}

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomBetween(float min, float max)
{
    return RandomUnit() * (max - min) + min;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomFrom(float base, float range)
{
    return RandomUnit() * range + base;
}

static __inline__ float Shorten(float length, float amount)
{
    return length - amount;
}

void HEALTHUP_Update__FP6PLAYER(PLAYER *player)
{
    VEC4 pos;
    int i;

    switch (g_Healthup.phase) {
    case 1: {
        float t = g_Healthup.introTime / 90.0f;

        if (g_pActivePlayer.player->gadgets->unk_44 == 0) {
            Add(&pos, &player->pos, &g_healthup_fx_ofs_ratchet);
        } else {
            Add(&pos, &player->pos, &D_L01_0027DE28);
        }
        HEALTHUP_Effect__FP4VEC4P4VEC3fP11HEALTHUP_FX(&pos, (VEC3 *)&player->up, 1.0f - t, &g_healthup_fx);
        g_Healthup.introTime -= 1.0f;
        if (g_Healthup.introTime <= 0.0f) {
            g_Healthup.introTime = 0.0f;
            g_Healthup.moveTime = 30.0f;
            g_Healthup.phase = 2;
        }
        if (!(g_Healthup.introTime < 40.0f) || RandomInt(3) != 0) {
            return;
        }
        g_Healthup.sparkTime = 4.0f;
        break;
    }
    case 2: {
        float t = g_Healthup.moveTime / 30.0f;
        const MATRIX4 *camera;
        VEC4 toCamera;
        VEC4 end;

        if (g_pActivePlayer.player->gadgets->unk_44 == 0) {
            Add(&pos, &player->pos, &g_healthup_fx_ofs_ratchet);
        } else {
            Add(&pos, &player->pos, &D_L01_0027DE28);
        }
        if (GetCameraMatrix() != 0) {
            camera = GetCameraMatrix();
        } else {
            camera = &g_identityMatrix;
        }
        Subtract(&toCamera, &pos, &camera->pos);
        SetLength(&toCamera, 2.0f);
        Add4(&end, &toCamera, &camera->pos);
        Lerp(&pos, &pos, &end, 1.0f - t);
        HEALTHUP_Effect__FP4VEC4P4VEC3fP11HEALTHUP_FX(&pos, (VEC3 *)&player->up, 1.0f, &g_healthup_fx);
        g_Healthup.moveTime -= 1.0f;
        if (g_Healthup.moveTime <= 0.0f) {
            g_Healthup.phase = 3;
            g_Healthup.moveTime = 0.0f;
            g_Healthup.sparkTime = 50.0f;
            return;
        }
        if (RandomInt(2) != 0) {
            return;
        }
        g_Healthup.sparkTime = 4.0f;
        break;
    }
    case 3:
        break;
    case 0:
    default:
        return;
    }

    Copy(&pos, &player->pos);
    pos.x += RandomBetween(-0.3f, 0.3f);
    pos.z += RandomBetween(-0.3f, 0.3f);
    {
        VEC4 velocity = {0.0f, 0.03f, 0.0f, 0.0f};

        for (i = 0; i < 1; i++) {
            float size = RandomFrom(20.0f, 70.0f);
            float spin = 0.0f;
            float height = Shorten(size, 10.0f);
            Particle *spark;

            spark = SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(1, &pos, &velocity,
                0.05f, spin, size, height, 0.1f, 0.0f, 0xFFFF4020, 1.0f, 1, 0x66, 1, 0, 0, 0);
            if (spark != 0) {
                SparkData *data = &spark->data;

                spark->update = HEALTHUP_SparkSprite_Update__FP8Particle;
                data->offsetX = pos.x - player->pos.x;
                data->offsetZ = pos.z - player->pos.z;
            }
            spark = SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(0, &pos, &velocity,
                0.025f, spin, size, height, -0.05f, 0.0f, 0xFFFFFFFF, 1.0f, 3, 0x11D, 1, 0, 0, 0);
            if (spark != 0) {
                SparkData *data = &spark->data;

                spark->update = HEALTHUP_SparkSprite_Update__FP8Particle;
                data->offsetX = pos.x - player->pos.x;
                data->offsetZ = pos.z - player->pos.z;
            }
        }
    }
    g_Healthup.sparkTime -= 1.0f;
    if (g_Healthup.sparkTime <= 0.0f) {
        g_Healthup.sparkTime = 0.0f;
        g_Healthup.phase = 0;
    }
}
