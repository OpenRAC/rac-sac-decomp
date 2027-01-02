/* Mine_Fire__FP4MobyPC4VEC3T1 -- 920 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches a mine from one point so that it lands on another, turns it away from its path and
 * resets its state for the flight.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MineConfig {
    char pad_00[0x10];
    float gravity;                  /* 0x10 */
    float speed;                    /* 0x14 */
} MineConfig;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct PLAYER {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct FrameCounter {
    unsigned int frames;            /* 0x00 */
} FrameCounter;

typedef struct MineState {
    char pad_000[8];
    VEC3 velocity;                  /* 0x008 */
    char pad_014[0x2C];
    int level;                      /* 0x040 */
    float fireFrame;                /* 0x044 */
    unsigned char hasMod16;         /* 0x048 */
    unsigned char hasMod17;         /* 0x049 */
    char pad_04A[0x186];
    unsigned int sound;             /* 0x1D0 */
} MineState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 position;                  /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    MineState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const MineConfig G_mineConfig;
extern ActivePlayer g_pActivePlayer;
extern FrameCounter g_frameCount;
extern const VEC3 D_L03_002D1CE8;
extern const SOUND_ASSET_HANDLE D_L03_003DA6E0;

extern float sqrtf(float x);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void Mine_KillElectricEffects__FP4Moby(Moby *self);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h,
    float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* Scales a vector to unit length on the ground plane and returns the length it had. */
static __inline__ float NormalizeFlat(VEC3 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void ScaleFlat(VEC3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

void Mine_Fire__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *start, const VEC3 *target)
{
    MineState *state = self->state;
    VEC3 offset;
    VEC3 position;
    float distance;
    float time;
    float drop;

    Subtract(&state->velocity, target, start);
    distance = NormalizeFlat(&state->velocity);
    ScaleFlat(&state->velocity, G_mineConfig.speed);
    time = distance / G_mineConfig.speed;
    drop = G_mineConfig.gravity * 0.5f;
    state->velocity.y = state->velocity.y / time + drop * time - drop;

    NormalizeOr((VEC3 *)&self->forward, &state->velocity, &g_pActivePlayer.player->forward);
    Negate((VEC3 *)&self->forward, (VEC3 *)&self->forward);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->left, (VEC3 *)&self->up, (VEC3 *)&self->forward);
    self->left.w = 0.0f;
    self->forward.w = 0.0f;
    self->up.w = 0.0f;
    self->position.w = 1.0f;

    offset = D_L03_002D1CE8;
    Add(&position, start, &offset);
    Copy((VEC3 *)&self->position, &position);

    state->fireFrame = (float)g_frameCount.frames;
    self->mode = 0;
    self->timer = 250.0f;
    state->level = GADGET_GetData__FUi(9)->level;
    state->hasMod16 = GADGET_IsModInstalled__FUiUi(9, 0x16);
    state->hasMod17 = GADGET_IsModInstalled__FUiUi(9, 0x17);
    Mine_KillElectricEffects__FP4Moby(self);
    MOBY_StopSound__FUi(state->sound);
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA6E0,
        1.0f, 1.0f, 1, 1.0f, 0, 0);
}
