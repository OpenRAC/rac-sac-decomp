/* Ryno_Fire__FP4MobyPC4VEC3T1T0 -- 700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches one rocket of the RYNO. Without a target every other rocket, at random,
 * leaves in a direction spread around the aim.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                  /* 0x00 */
    VEC4 at;                    /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

struct PLAYER;

typedef struct RynoState {
    struct PLAYER *owner;       /* 0x00 */
} RynoState;

typedef struct Moby {
    char pad_00[0x58];
    RynoState *state;           /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int rand(void);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(struct PLAYER *player);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Moby *RynoRocket_Spawn__FPC4VEC3T0fUiP4Moby(const VEC3 *pos, const VEC3 *dir, float speed, unsigned int level, Moby *target);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, struct PLAYER *player);

/* Random number from 0 to 1. */
static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void ScaleBy(VEC3 *out, float k, const VEC3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Normalizes a vector; one without length is replaced by the fallback. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        Copy(out, fallback);
        return;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

void Ryno_Fire__FP4MobyPC4VEC3T1T0(Moby *self, const VEC3 *pos, const VEC3 *aim, Moby *target)
{
    RynoState *state = self->state;
    struct PLAYER *owner = state->owner;
    GadgetData *data = GADGET_GetData__FUi(10);
    VEC3 dir;
    Moby *rocket;

    if (target == 0 && (rand() & 1)) {
        const MATRIX4 *matrix = PLAYER_GetAimMatrix__FP6PLAYER(state->owner);
        float angle = RandomUnit() * 2.0f * 3.14159274f;
        VEC2 spread;
        VEC3 along, across;

        spread.x = cosf(angle);
        spread.y = sinf(angle);
        if (spread.x < 0.0f) {
            spread.x = -spread.x;
        }
        ScaleBy(&along, spread.x * 3.0f, (const VEC3 *)&matrix->at);
        Cross(&across, aim, (const VEC3 *)&matrix->at);
        Scale(&across, &across, spread.y * 3.0f);
        Scale(&dir, aim, 10.0f);
        Add(&dir, &dir, &along);
        Add(&dir, &dir, &across);
        NormalizeOr(&dir, &dir, aim);
    } else {
        Copy(&dir, aim);
    }
    rocket = RynoRocket_Spawn__FPC4VEC3T0fUiP4Moby(pos, &dir, 48.0f * (1.0f / 50.0f), data->level, target);
    if (rocket != 0) {
        MOBY_SetOwner__FP4MobyP6PLAYER(rocket, owner);
    }
}
