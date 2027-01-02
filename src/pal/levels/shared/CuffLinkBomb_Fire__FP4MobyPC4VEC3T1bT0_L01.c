/* CuffLinkBomb_Fire__FP4MobyPC4VEC3T1bT0 -- 1144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws a cuff link bomb from one point to another: works out the speed that makes it
 * land there under gravity, adds the player's own movement, turns the bomb along its
 * flight, sets up its fields and starts the sounds.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct CuffLinkBombState {
    char pad_00[0x10];
    struct Moby *target;                    /* 0x10 */
    float springSpeed;                      /* 0x14 */
    float timeToTarget;                     /* 0x18 */
    VEC3 velocity;                          /* 0x1C */
    VEC3 blastPos;                          /* 0x28 */
    int unk_34;
    float scale;                            /* 0x38 */
    char pad_3C[0x50];
    unsigned int level;                     /* 0x8C */
} CuffLinkBombState;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    float rightW;
    VEC3 up;                                /* 0x10 */
    float upW;
    VEC3 forward;                           /* 0x20 */
    float forwardW;
    VEC3 pos;                               /* 0x30 */
    float posW;
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    CuffLinkBombState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    VEC3 right;                             /* 0x000 */
    float pad_00C;
    VEC3 up;                                /* 0x010 */
    float pad_01C;
    VEC3 forward;                           /* 0x020 */
    char pad_02C[0x154];
    VEC3 push;                              /* 0x180 */
    char pad_18C[0x21C];
    VEC3 platformVelocity;                  /* 0x3A8 */
} PLAYER;

typedef struct CuffLinkBombConfig {
    char pad_00[0x10];
    float gravity;                          /* 0x10 */
    float speed;                            /* 0x14 */
} CuffLinkBombConfig;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;                     /* 0x5C */
} GadgetData;

typedef struct AudioEventParams {
    float volume;                           /* 0x00 */
    float pitch;                            /* 0x04 */
    float near;                             /* 0x08 */
    float far;                              /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    unsigned char unk_14;                   /* 0x14 */
} AudioEventParams;

typedef struct SOUND_ASSET_HANDLE {
    int bank;
    int index;
} SOUND_ASSET_HANDLE;

typedef struct ActivePlayer {
    PLAYER *player;                         /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const CuffLinkBombConfig G_cuffLinkBombConfig;
extern const SOUND_ASSET_HANDLE D_L01_003ACD20[];
extern const AudioEventParams D_L01_002ABAD8;
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float range, unsigned char b, int c);

extern const VEC4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *forward, const VEC3 *up);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, void *matrix, float x, float y, float z);

extern void AudioEvent_Create__FffffPC4VEC3Uib(float volume, float pitch, float near, float far, const VEC3 *pos,
    unsigned int flags, int a);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Makes the flat part of a vector one unit long and returns the length it had. */
static __inline__ float NormalizeFlat(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void ScaleFlat(VEC3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static __inline__ void AddFlat(VEC3 *v, const VEC3 *other, float scale)
{
    v->x += other->x * scale;
    v->z += other->z * scale;
}

/* Takes the fallback for vectors that are almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        float scale = 1.0f / sqrtf(lengthSq);

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void PlayEvent(const AudioEventParams *event, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(event->volume, event->pitch, event->near, event->far, pos, event->flags,
        event->unk_14);
}

void CuffLinkBomb_Fire__FP4MobyPC4VEC3T1bT0(Moby *self, const VEC3 *from, const VEC3 *to, int addPush, Moby *target)
{
    CuffLinkBombState *state = self->state;
    float distance;
    float time;
    float halfGravity;
    int sound;

    Copy(&state->blastPos, from);
    sound = 2;
    if (state->level >= 3)
        sound = 3;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACD20[sound], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    Subtract(&state->velocity, to, from);
    distance = NormalizeFlat(&state->velocity);
    ScaleFlat(&state->velocity, G_cuffLinkBombConfig.speed);
    time = distance / G_cuffLinkBombConfig.speed;
    halfGravity = G_cuffLinkBombConfig.gravity * 0.5f;
    state->velocity.y = state->velocity.y / time + halfGravity * time - halfGravity;
    AddTo(&state->velocity, &g_pActivePlayer.player->platformVelocity);
    state->timeToTarget = time;
    state->target = target;
    state->springSpeed = 0.0f;
    if (addPush && target == 0) {
        PLAYER *player = g_pActivePlayer.player;

        if (Dot((const VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(player)[2], &player->forward) > 0.7f)
            AddFlat(&state->velocity, &player->push, 0.66666663f);
    }
    NormalizeOr(&self->up, &state->velocity, &g_pActivePlayer.player->forward);
    Negate(&self->up);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&self->right, &self->forward, &self->up);
    self->rightW = 0.0f;
    self->upW = 0.0f;
    self->forwardW = 0.0f;
    self->posW = 1.0f;
    state->scale = 0.25f;
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, self, state->scale, state->scale, state->scale);
    Copy(&self->pos, from);
    self->mode = 0;
    self->phase = 1;
    self->timer = 250.0f;
    state->level = GADGET_GetData__FUi(12)->level;
    PlayEvent(&D_L01_002ABAD8, &self->pos);
}
