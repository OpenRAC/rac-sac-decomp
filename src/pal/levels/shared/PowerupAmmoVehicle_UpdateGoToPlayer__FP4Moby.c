/* PowerupAmmoVehicle_UpdateGoToPlayer__FP4Moby -- 828 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame steering of an ammo pickup that flies to the player. Close enough, it
 * is collected; too far away, it is destroyed. Otherwise it moves along its
 * direction at a speed that grows up to a limit, and its direction turns toward the
 * player faster once that limit is reached.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PickupFlight {
    VEC3 direction;                 /* 0x00 */
    float speed;                    /* 0x0C */
} PickupFlight;

struct PLAYER;

typedef struct PickupState {
    struct PLAYER *player;          /* 0x00 */
} PickupState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x18];
    PickupFlight *flight;           /* 0x54 */
    PickupState *state;             /* 0x58 */
} Moby;

typedef struct MobyRef {
    Moby *moby;                     /* 0x00 */
} MobyRef;

extern MobyRef g_cvPMoby;
extern float sqrtf(float x);
extern void PowerupAmmoVehicle_PlayerPickup__FP4MobyP6PLAYER(Moby *self, struct PLAYER *player);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Approach(VEC3 *v, const VEC3 *target, float rate)
{
    v->x = (target->x - v->x) * rate + v->x;
    v->y = (target->y - v->y) * rate + v->y;
    v->z = (target->z - v->z) * rate + v->z;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < 9.5367432e-07f)) {
        float scale = 1.0f / sqrtf(length2);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ void GetVectorToPlayer(VEC3 *out, const Moby *from)
{
    Copy(out, &g_cvPMoby.moby->position);
    out->y = out->y + 0.6f;
    Sub(out, out, &from->position);
}

void PowerupAmmoVehicle_UpdateGoToPlayer__FP4Moby(Moby *self)
{
    VEC3 toPlayer;
    PickupFlight *flight = self->flight;
    PickupState *state = self->state;
    float distance2;

    GetVectorToPlayer(&toPlayer, self);
    distance2 = toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y + toPlayer.z * toPlayer.z;
    if (distance2 < 0.5625f) {
        PowerupAmmoVehicle_PlayerPickup__FP4MobyP6PLAYER(self, state->player);
    } else if (distance2 > 1024.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        VEC3 aim;
        VEC3 limit;

        AddScaled(&self->position, &self->position, &flight->direction, flight->speed);
        flight->speed = flight->speed + 1.8f * (1.0f / 25.0f);
        limit.x = 30.0f * (1.0f / 25.0f);
        flight->speed = *Min(&flight->speed, &limit.x);
        GetVectorToPlayer(&aim, self);
        Normalize(&aim);
        if (flight->speed < 30.0f * (1.0f / 25.0f))
            Approach(&flight->direction, &aim, 0.08f);
        else if (flight->direction.y > 0.0f)
            Approach(&flight->direction, &aim, 0.2f);
        else
            Copy(&flight->direction, &aim);
    }
}
