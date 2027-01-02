/* PostAnimCallback__17ClankAerialAttackP4Moby -- 700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the flames of the rocket boots and, once the animation has reached its throwing point,
 * throws nine smoke bombs from both hands at slightly random places around the ground below.
 */

struct ClankRocketConfig;

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby Moby;

typedef struct ClankRocketData {
    float flame[2];             /* 0x00 */
    float dust[2];              /* 0x08 */
    float smoke[2];             /* 0x10 */
} ClankRocketData;

/* What the attack remembers from one frame to the next. */
typedef struct AerialAttackData {
    ClankRocketData rockets;    /* 0x00: particles due for each boot */
    int sound;                  /* 0x18 */
    float gravity;              /* 0x1C */
    float cameraSpeed;          /* 0x20 */
    float cameraHeight;         /* 0x24 */
    float cameraLimit;          /* 0x28 */
    int phase;                  /* 0x2C */
    unsigned char thrown;       /* 0x30 */
} AerialAttackData;

typedef struct CLANK {
    VEC4 right;                 /* 0x000 */
    VEC4 up;                    /* 0x010 */
    VEC4 forward;               /* 0x020 */
    char pad_030[0x150];
    VEC4 motion;                /* 0x180 */
    char pad_190[0xAC];
    VEC3 groundPos;             /* 0x23C */
    char pad_248[0x18];
    Moby *moby;                 /* 0x260 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0xC];
    AerialAttackData *data;     /* 0x0C */
    CLANK *clank;               /* 0x10 */
} StateMachine;

typedef struct ClankAerialAttack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} ClankAerialAttack;

extern const struct ClankRocketConfig D_L01_002AB390;
extern const VEC2 D_L01_002AB4E0[9];
extern int rand(void);
extern float sqrtf(float x);
extern void CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(Moby *moby, VEC4 *motion, ClankRocketData *data, const struct ClankRocketConfig *config);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int scale, int normalize);
extern void SmokeBomb_Create__FPC4VEC3T0i(const VEC3 *start, const VEC3 *target, int delay);

static __inline__ int IsInPhase(const AerialAttackData *data, int phase)
{
    return data->phase == phase;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaledFlat(VEC3 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->z * scale;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* A random point of a disc. */
static __inline__ void RandomInDisc(VEC2 *out, float radius)
{
    float width;

    out->y = RandomRange(-radius, radius);
    width = sqrtf(radius * radius - out->y * out->y);
    out->x = RandomRange(-width, width);
}

void PostAnimCallback__17ClankAerialAttackP4Moby(ClankAerialAttack *self, Moby *moby)
{
    AerialAttackData *data = self->machine->data;
    CLANK *clank;

    if (!IsInPhase(data, 1))
        return;
    clank = self->machine->clank;
    CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(clank->moby, &clank->motion, &data->rockets, &D_L01_002AB390);
    if (!data->thrown && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.4f) {
        VEC3 rightHand;
        VEC3 leftHand;
        int delay = 0;
        unsigned int i;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(clank->moby, &rightHand, 0x2A, 1, 0);
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(clank->moby, &leftHand, 0x20, 1, 0);
        data->thrown = 1;
        for (i = 0; i < 9; i++, delay += 2) {
            VEC3 target;
            VEC2 offset;
            const VEC3 *hand = D_L01_002AB4E0[i].x >= 0.0f ? &rightHand : &leftHand;
            float side = D_L01_002AB4E0[i].x * 0.7f;
            float ahead = D_L01_002AB4E0[i].y * 0.7f;

            CopyVec3(&target, &clank->groundPos);
            AddScaledFlat(&target, &clank->right, side);
            AddScaledFlat(&target, &clank->forward, ahead);
            RandomInDisc(&offset, 0.2f);
            target.x += offset.x;
            target.z += offset.y;
            SmokeBomb_Create__FPC4VEC3T0i(hand, &target, delay);
        }
    }
}
