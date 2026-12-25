/* ArenaWeight_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches an arena weight that is hit. It flies the way the player faces, or towards the first
 * target nearby that lies close to that direction, turned by the angle of its dispenser.
 * The height of the way to a target is computed, then replaced by zero. The result of the first
 * sound call is dropped. The list of targets has room for 16, the search is limited to 12.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct WeightState {
    Moby *dispenser;                /* 0x00 */
    float targetHeight;             /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    VEC3 direction;                 /* 0x14 */
    float flightTime;               /* 0x20 */
    float angle;                    /* 0x24 */
    char pad_28[0x18];
    int sound;                      /* 0x40 */
} WeightState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WeightState *state;             /* 0x58 */
};

typedef struct PLAYER {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L14_003D8578;
extern SOUND_ASSET_HANDLE D_L14_003D8580;
extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **found, int max,
    const VEC3 *center, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void ArenaWeightDispenser_WeightHit__FP4Moby(Moby *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int follow, float range, unsigned char priority, int flags);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *v, const VEC3 *other)
{
    v->x -= other->x;
    v->y -= other->y;
    v->z -= other->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    return x * x + y * y + z * z;
}

/* Brings a vector of known squared length to the wanted length, or takes the fallback when it is too short. */
static __inline__ void RescaleOr(VEC3 *out, const VEC3 *v, float lengthSquared, float epsilon, float length,
    const VEC3 *fallback)
{
    if (lengthSquared < epsilon) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = length / sqrtf(lengthSquared);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

/* The unit vector of a direction, or the fallback when the direction is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    RescaleOr(out, v, LengthSquared(v), 1.0f / 1048576.0f, 1.0f, fallback);
}

int ArenaWeight_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float amount, int type,
    int strength, const void *position, const void *direction, Moby *source)
{
    WeightState *state = self->state;

    if (self->mode != 2) {
        Moby *targets[16];
        VEC3 heading;
        int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(targets, 12, &self->pos,
            50.0f, 0x29, 1, 2, 1);
        int i;

        Copy(&heading, &g_pActivePlayer.player->forward);
        for (i = 0; i < count; i++) {
            VEC3 toTarget;
            float minCosine;

            Copy(&toTarget, &targets[i]->pos);
            Subtract(&toTarget, &self->pos);
            toTarget.y = 0.0f;
            NormalizeOr(&toTarget, &toTarget, &heading);
            minCosine = 0.95f;
            if (Dot(&heading, &toTarget) > minCosine) {
                Copy(&heading, &toTarget);
                break;
            }
        }
        VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&heading, &heading, state->angle);
        Copy(&state->direction, &heading);
        state->flightTime = 0.0f;
        self->mode = 2;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D8578, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D8580, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        ArenaWeightDispenser_WeightHit__FP4Moby(state->dispenser);
    }
    return 0;
}
