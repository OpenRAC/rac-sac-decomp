/* BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb -- 1792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a bee mine thrown by a player: places it at a point, turned towards the throw,
 * gives it a random spin and its starting values, and sizes it. A super hive has at least
 * the third power level, is bigger, creates its swarm and lands at once. As in the retail code,
 * the fourth components of the right and up axes are cleared twice.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    struct BeeMineState *state;     /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct BeeMineState {
    struct PLAYER *player;          /* 0x000 */
    WorldGridTransientLink link;    /* 0x004 */
    VEC3 gravity;                   /* 0x01C */
    Moby *swarm;                    /* 0x028 */
    VEC3 spinAxis;                  /* 0x02C */
    unsigned int beesSpawned;       /* 0x038 */
    VEC3 velocity;                  /* 0x03C */
    float spinSpeed;                /* 0x048 */
    float alpha;                    /* 0x04C */
    unsigned int hoverFrames;       /* 0x050 */
    float scale;                    /* 0x054 */
    SoundHandle buzzSound;                  /* 0x058 */
    char pad_5C[0x280];
    unsigned int fallFrames;        /* 0x2DC */
    float hoverHeight;              /* 0x2E0 */
    float hoverAngle;               /* 0x2E4 */
    unsigned int level;             /* 0x2E8 */
    float groundHeight;             /* 0x2EC */
    float unk_2F0;                  /* 0x2F0 */
    float unk_2F4;                  /* 0x2F4 */
    int beesLeft;                   /* 0x2F8 */
    unsigned char jetStarted;       /* 0x2FC */
    unsigned char scoutSent;        /* 0x2FD */
    unsigned char hasMod8;          /* 0x2FE */
    unsigned char hasMod7;          /* 0x2FF */
    unsigned char superHive;        /* 0x300 */
} BeeMineState;

extern const MATRIX4 g_identityMatrix;
extern SoundHandle G_invalidSoundHandle;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int id);
extern int GADGET_IsModInstalled__FUiUi(unsigned int id, unsigned int mod);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char flags);
extern int BeeMine_CreateSwarmManager__FP4Moby(Moby *self);
extern void BeeMine_LandHive__FP4Moby(Moby *self);

/* Returns the larger of two values, given by address. */
static __inline__ const int *Max(const int *a, const int *b)
{
    const int *result = b;

    if (*b < *a)
        result = a;
    return result;
}

static __inline__ int Highest(int a, int b)
{
    return *Max(&a, &b);
}

static __inline__ int GetLevel(int superHive)
{
    if (superHive) {
        return Highest(GADGET_GetCurrentPowerLevel__FUi(4), 3);
    }
    return GADGET_GetCurrentPowerLevel__FUi(4);
}

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void ScaleBy(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(lengthSquared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Makes the other two axes of a matrix fit its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *forward, const VEC4 *up)
{
    Copy(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

#define RAND_SIGNED(limit) ((float)rand() * (2.0f * (limit) * 4.65661287e-10f) - (limit))

static __inline__ float RandomUnit(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + RandomUnit() * range;
}

/* Random direction, evenly spread over the sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = RAND_SIGNED(1.0f);
    angle = RAND_SIGNED(3.14159274f);
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ void SetFlag(Moby *moby, int bit, int on)
{
    moby->flags = (moby->flags & ~(1 << bit)) | (on << bit);
}

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner, int kind)
{
    link->kind = kind;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

Moby *BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(struct PLAYER *player, const MATRIX4 *matrix, const VEC3 *pos,
    const VEC3 *direction, float speed, int superHive)
{
    unsigned int level = GetLevel(superHive);
    Moby *self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFF0716F3, level >= 3 ? 0x4143F293 : 0xFF0716F3, &g_identityMatrix, 0);
    BeeMineState *state;
    float scale;

    if (self == 0)
        return 0;
    self->matrix.right.w = 0.0f;
    self->matrix.up.w = 0.0f;
    self->matrix.forward.w = 0.0f;
    self->matrix.pos.w = 1.0f;
    state = self->state;
    state->player = player;
    BuildBasis(&self->matrix, direction, &matrix->up);
    Copy(&self->matrix.pos, pos);
    ScaleBy(&state->velocity, speed, direction);
    Scale(&state->gravity, (const VEC3 *) &matrix->up, -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
    RandomDirection(&state->spinAxis);
    state->spinSpeed = RandomRange(3.14159274f * (1.0f / 25.0f), 6.28318548f * (1.0f / 25.0f));
    state->superHive = superHive;
    state->swarm = 0;
    state->buzzSound = G_invalidSoundHandle;
    state->alpha = 255.0f;
    state->hoverFrames = 0;
    scale = 0.25f;
    if (superHive)
        scale = 3.0f;
    state->groundHeight = 0.0f;
    state->unk_2F0 = 0.0f;
    state->unk_2F4 = 0.0f;
    state->beesSpawned = 0;
    state->fallFrames = 0;
    state->jetStarted = 0;
    state->scoutSent = 0;
    state->hoverHeight = 0.0f;
    state->hoverAngle = 0.0f;
    state->level = level;
    state->scale = scale;
    state->beesLeft = 20;
    state->hasMod8 = GADGET_IsModInstalled__FUiUi(4, 8) && !state->superHive;
    state->hasMod7 = GADGET_IsModInstalled__FUiUi(4, 7) && !state->superHive;
    SetFlag(self, 5, !state->superHive);
    self->flags |= 0x5400;
    InitLink(&state->link, self, 2);
    if (state->superHive) {
        BeeMine_CreateSwarmManager__FP4Moby(self);
        BeeMine_LandHive__FP4Moby(self);
    }
    SetLength(&self->matrix.up, state->scale);
    SetLength(&self->matrix.forward, state->scale);
    SetLength(&self->matrix.right, state->scale);
    return self;
}
