/* CLANK_Update__FP6PLAYER -- 1552 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the player as Clank for one frame: runs his state, copies his matrix to the
 * object that is drawn, steers the camera, remembers the last safe places where he stood
 * and makes the glow of his body pulse.
 */

typedef struct { float x, y, z; } VEC3;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct State State;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                               /* 0x10 */
} ApeObj;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    int flags;                              /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;               /* 0x10 */
} MobyType;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 row[4];                            /* 0x00 */
    MobyType *type;                         /* 0x40 */
    char pad_44[8];
    ApeObj *object;                         /* 0x4C */
    char pad_50[0x14];
    int flags;                              /* 0x64 */
    char pad_68[3];
    unsigned char visible;                  /* 0x6B */
    unsigned int glow;                      /* 0x6C */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x198];
    EasedValue easedHeight;                 /* 0x1D4 */
    char pad_1EC[0x40];
    Moby *ground;                           /* 0x22C */
    char pad_230[0x30];
    Moby *moby;                             /* 0x260 */
    int flags;                              /* 0x264 */
    char pad_268[0x4F4];
    float f75C;                             /* 0x75C */
    char pad_760[0x358];
    State *state;                           /* 0xAB8 */
    char pad_ABC[0x38];
    int stateWalk;                          /* 0xAF4 */
    char pad_AF8[0x4EC];
    VEC3 safePlace[3];            /* 0xFE4 */
    float safeTime;                         /* 0x1008 */
    unsigned char safeCount;                /* 0x100C */
    char pad_100D[0xFF];
    float lookUp;                           /* 0x110C */
    float lookUpSpeed;                      /* 0x1110 */
    unsigned char lookUpEasing;             /* 0x1114 */
    unsigned char lookUpForced;             /* 0x1115 */
    char pad_1116[0xD6];
    float glowPhase;                        /* 0x11EC */
    struct {
        unsigned int glow : 1;
        unsigned int f1 : 1;
        unsigned int landed : 1;
        unsigned int rest : 29;
    } glowFlags;                            /* 0x11F0 */
} PLAYER;

typedef struct McpState {
    char pad_000[0x2F8];
    signed char levelId;                    /* 0x2F8 */
} McpState;

extern McpState *g_pMcpGlobals;
extern unsigned char g_player_inPrimaryUpdate;
extern float fabsf(float x);
extern void CLANK_StateUpdate__FP6PLAYER(PLAYER *player);
extern void CLANK_PostUpdate__FP6PLAYER(PLAYER *player);
extern void Dirty__6ApeObj(ApeObj *object);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);

extern void CAMDRIVER_SetCollisionParameters__Ffffffffffffffffffff(float a, float b, float c, float d, float e, float f,
    float g, float h, float i, float j, float k, float l, float m, float n, float o, float p, float q, float r, float s);

extern unsigned char GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void Bolt_SetBoltPlayerThreshold__Ff(float distance);

static __inline__ void EasedValue_SetLimits(EasedValue *v, float acceleration, float deceleration, float maxSpeed)
{
    v->acceleration = acceleration;
    v->deceleration = deceleration;
    v->maxSpeed = maxSpeed;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float HorizontalDistSq(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ void SetRow(VEC3 *v, const VEC4 *a)
{
    float x = a->x; float y = a->y; float z = a->z;
    v->x = x; v->y = y; v->z = z;
}

static __inline__ void FromMoby(AMtx *m, const Moby *a)
{
    SetRow((VEC3 *)&m->row[0], &a->row[0]);
    SetRow((VEC3 *)&m->row[1], &a->row[1]);
    SetRow((VEC3 *)&m->row[2], &a->row[2]);
    SetRow((VEC3 *)&m->row[3], &a->row[3]);
}

static __inline__ void SetFlag(int *flags, int bit, int on)
{
    *flags = (*flags & ~(1 << bit)) | on << bit;
}

static __inline__ unsigned char IsLookUpForced(const PLAYER *player)
{
    return player->lookUpForced;
}

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

/* Moves a value to its target like a damped spring. */
static __inline__ void Spring(float *value, float *speed, float target)
{
    float distance = *value - target;
    float change = (*speed + distance * (3.0f * (1.0f / 25.0f))) * 0.904837f;
    float next = change + distance * 0.904837f;

    *speed = change - next * (3.0f * (1.0f / 25.0f));
    *value = next + target;
}

static __inline__ const int *MinOf(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

/* Lets the glow fade in and out once every two seconds; it is stored in one colour byte. */
static __inline__ void PulseGlow(unsigned int *glow, float *phase, int isLastLevel, float step)
{
    int shift = isLastLevel ? 0 : 8;
    float level = *phase < 1.0f ? *phase : 2.0f - *phase;

    *glow = (int)(level * 88.0f + 112.0f) << shift | 0xFF000000;
    *phase += step;
    if (*phase >= 2.0f) {
        *phase -= 2.0f;
    }
}

void CLANK_Update__FP6PLAYER(PLAYER *player)
{
    AMtx matrix;

    EasedValue_SetLimits(&player->easedHeight, 0.35f, 0.2f, 10000.0f);
    player->f75C = 0.4f;
    if (player->glowFlags.landed) {
        if (player->flags & 0x100000) {
            player->flags &= ~0x100000;
        }
        if (!g_player_inPrimaryUpdate) {
            player->glowFlags.landed = 0;
        }
    }
    SetFlag(&player->flags, 12, player->state != (State *)&player->stateWalk);
    CLANK_StateUpdate__FP6PLAYER(player);
    CLANK_PostUpdate__FP6PLAYER(player);
    FromMoby(&matrix, player->moby);
    Object_SetMatrix(player->moby->object, &matrix);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(3.0f, 0, 1.0f, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.626f, 0, 1.0f, 2);
    if ((player->flags & 2) || player->lookUpForced) {
        if (player->lookUpEasing || IsLookUpForced(player)) {
            Spring(&player->lookUp, &player->lookUpSpeed, 0.3f);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(player->lookUp, 0, 1.0f, 1);
            if (fabsf(0.3f - player->lookUp) <= 0.05f) {
                player->lookUpEasing = 0;
                player->lookUpForced = 0;
            }
        } else {
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 0, 1.0f, 2);
        }
    } else {
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(player->lookUp, 0, 1.0f, 2);
    }
    CAMDRIVER_SetCollisionParameters__Ffffffffffffffffffff(0.2f, 0.5f, 0.2f, 0.0f, -0.15f, 0.2f, 0.05f, 1.01f, 1.0f, 0.6f,
        12.0f * (1.0f / 25.0f), 0.3f, 0.0f, 0.0f, 0.5f, 0.05f, 1.2f, 1.0f, 0.1f);
    player->safeTime += 1.0f / 25.0f;
    if ((player->flags & 2) && player->safeTime > 0.33f
        && (player->ground == 0 || !(player->ground->type->collision->flags & 0x1800))) {
        unsigned int i, last;

        for (i = 0; i < player->safeCount; i++) {
            if (HorizontalDistSq(&player->pos, &player->safePlace[i]) <= 1.0f) {
                goto glow;
            }
        }
        player->safeTime = 0.0f;
        for (last = 3 - 1; last > 0; last--) {
            Copy(&player->safePlace[last], &player->safePlace[last - 1]);
        }
        Copy(&player->safePlace[0], &player->pos);
        player->safePlace[0].y += 0.01f;
        {
            int count = player->safeCount + 1;
            int most = 3;

            player->safeCount = *MinOf(&count, &most);
        }
    }
glow:
    if (player->moby != 0 && !(player->moby->flags & 0x20)
        && (!(player->moby->flags & 0x40) || player->moby->visible)) {
        PulseGlow(&player->moby->glow, &player->glowPhase, g_pMcpGlobals->levelId == 13, 0.5f * (1.0f / 25.0f));
    } else {
        player->moby->glow = 0;
    }
    if (GADGET_PlayerHasGadget__FUi(35)) {
        Bolt_SetBoltPlayerThreshold__Ff(12.0f);
    }
}
