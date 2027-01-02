/* PowerupAmmo_UpdateGoToPlayer__FP4Moby -- 1000 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame steering of an ammo pickup that flies to the player. It bounces off when
 * the player no longer needs the ammo or the value at 0x274 has run out, is collected
 * when close enough and destroyed when too far away. Otherwise it moves along its
 * direction at a speed that grows up to a limit, and its direction turns toward the
 * player.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19B5F0.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PickupFlight {
    VEC3 direction;                 /* 0x00 */
    float speed;                    /* 0x0C */
    char pad_10[8];
    unsigned char gadget;           /* 0x18 */
} PickupFlight;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x238];
    float unk_274;                  /* 0x274 */
} PLAYER;

typedef struct PickupState {
    PLAYER *player;                 /* 0x00 */
} PickupState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    PickupFlight *flight;           /* 0x54 */
    PickupState *state;             /* 0x58 */
} Moby;

typedef struct GADGET_Data GADGET_Data;

extern float sqrtf(float x);
extern GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern int PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(Moby *self, PLAYER *player);
extern void PowerupAmmo_InitBounce__FP4Mobyb(Moby *self, int first);
extern void PowerupAmmo_PlayerPickup__FP4MobyP6PLAYERP11GADGET_Data(Moby *self, PLAYER *player, GADGET_Data *data);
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

/* A one-byte truth value, as returned by the engine's predicates. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ Bool8 IsOut(const PLAYER *player)
{
    Bool8 out;

    out.value = player->unk_274 <= 0.0f;
    return out;
}

static __inline__ void GetVectorToPlayer(VEC3 *out, const PLAYER *player, const Moby *from)
{
    Copy(out, &player->pos);
    out->y = out->y + 0.6f;
    Sub(out, out, &from->pos);
}

void PowerupAmmo_UpdateGoToPlayer__FP4Moby(Moby *self)
{
    VEC3 toPlayer;
    PickupState *state = self->state;
    PLAYER *player = state->player;
    PickupFlight *flight = self->flight;

    if (player != 0) {
        float distance2;
        GADGET_Data *gadget;

        GetVectorToPlayer(&toPlayer, player, self);
        distance2 = toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y + toPlayer.z * toPlayer.z;
        gadget = GADGET_GetData__FUi(flight->gadget);
        if (!PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(self, player) || IsOut(player).value) {
            PowerupAmmo_InitBounce__FP4Mobyb(self, 0);
        } else if (distance2 < 0.5625f) {
            PowerupAmmo_PlayerPickup__FP4MobyP6PLAYERP11GADGET_Data(self, state->player, gadget);
        } else if (distance2 > 1024.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            VEC3 aim;
            VEC3 limit;

            AddScaled(&self->pos, &self->pos, &flight->direction, flight->speed);
            flight->speed = flight->speed + 1.8f * (1.0f / 25.0f);
            limit.x = 10.0f * (1.0f / 25.0f);
            flight->speed = *Min(&flight->speed, &limit.x);
            GetVectorToPlayer(&aim, player, self);
            Normalize(&aim);
            if (flight->speed < (10.0f * (1.0f / 25.0f)))
                Approach(&flight->direction, &aim, 0.08f);
            else if (flight->direction.y > 0.0f)
                Approach(&flight->direction, &aim, 0.2f);
            else
                Copy(&flight->direction, &aim);
        }
    }
}
