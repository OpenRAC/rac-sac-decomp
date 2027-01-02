/* MoneyClipLure_Fire__FP4MobyPC4VEC3T1 -- 1004 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws the lure from one point to another, turns it along its path, and
 * removes the oldest lures that are still out.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LureState {
    char pad_00[0x44];
    VEC3 velocity;          /* 0x44 */
    VEC3 start;             /* 0x50 */
} LureState;

typedef struct Moby {
    VEC3 right;             /* 0x00 */
    float rightW;
    VEC3 up;                /* 0x10 */
    float upW;
    VEC3 forward;           /* 0x20 */
    float forwardW;
    VEC3 pos;               /* 0x30 */
    float posW;
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    LureState *state;       /* 0x58 */
    char pad_5C[8];
    int flags;              /* 0x64 */
    char pad_68[8];
    float timer;            /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;            /* 0x0C */
    char pad_10[0x2C];
    int mobyMax;            /* 0x3C */
    char pad_40[0xC];
    unsigned short mobyCount; /* 0x4C */
} MobyType;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;           /* 0x020 */
    char pad_02C[0x37C];
    VEC3 velocity;          /* 0x3A8 */
} PLAYER;

typedef struct MoneyClipLureConfig {
    char pad_00[0x10];
    float gravity;          /* 0x10 */
    float speed;            /* 0x14 */
} MoneyClipLureConfig;

extern struct { PLAYER *player; } g_pActivePlayer;
extern const MoneyClipLureConfig G_moneyClipLureConfig;

extern float sqrtf(float x);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *forward, const VEC3 *up);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MoneyClipLure_PhazeOut__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleFlat(VEC3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static __inline__ void Add(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

/* Gives v the horizontal length size and returns the one it had. */
static __inline__ float SetFlatLength(VEC3 *v, float size)
{
    float k = v->x * v->x + v->z * v->z;
    float length;

    if (k < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(k);
    k = size / length;
    v->x = k * v->x;
    v->z = k * v->z;
    return length;
}

/* Unit vector along in, or the fallback if in is too short. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        scale = 1.0f / sqrtf(lengthSq);
        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

void MoneyClipLure_Fire__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *from, const VEC3 *to)
{
    LureState *state = self->state;
    MobyType *type;
    float distance;
    float time;
    float halfGravity;

    Subtract(&state->velocity, to, from);
    distance = SetFlatLength(&state->velocity, 1.0f);
    ScaleFlat(&state->velocity, G_moneyClipLureConfig.speed);
    time = distance / G_moneyClipLureConfig.speed;
    halfGravity = G_moneyClipLureConfig.gravity * 0.5f;
    state->velocity.y = state->velocity.y / time + halfGravity * time - halfGravity;
    Add(&state->velocity, &g_pActivePlayer.player->velocity);
    NormalizeOr(&self->up, &state->velocity, &g_pActivePlayer.player->forward);
    Negate(&self->up);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&self->right, &self->forward, &self->up);
    self->rightW = 0.0f;
    self->upW = 0.0f;
    self->forwardW = 0.0f;
    self->posW = 1.0f;
    Copy(&state->start, from);
    Copy(&self->pos, from);
    self->mode = 1;
    self->timer = 250.0f;

    type = MOBY_GetType__FUi(0x940D598D);
    if (type != 0 && type->mobyCount >= 2) {
        unsigned int extra = type->mobyCount - 1;
        unsigned int i;

        for (i = 0; i < extra; i++) {
            Moby *oldest = 0;
            Moby *end = type->mobys + type->mobyMax;
            Moby *moby;
            float lowest = 2147483904.0f;

            for (moby = type->mobys; moby != end; moby++) {
                if ((moby->flags & 1) && moby->mode != 1 && moby != self && moby->timer < lowest) {
                    lowest = moby->timer;
                    oldest = moby;
                }
            }
            if (oldest != 0) {
                MoneyClipLure_PhazeOut__FP4Moby(oldest);
                MOBY_DestroyMoby__FP4MobybN21(oldest, 1, 1, 1);
            }
        }
    }
    MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
}
