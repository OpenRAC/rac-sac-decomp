/* PowerupHealthVehicle_InitGoToPlayer__FP4MobyP6PLAYER -- 648 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the flight of a health pickup to a player: every flame gets a start point and
 * a direction fanned out around the line to the player, and the player is healed.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PowerupHealth_InitGoToPlayer__FP4MobyP6PLAYER_L03.c.
 */

typedef struct { float x, y, z; } VEC3;

/* Health pickups: the five flame particles that fly to the player. */
typedef struct FlameLink {
    VEC3 offset;                            /* 0x00 */
    struct Moby *target;                    /* 0x0C */
    int w10;
    float sine;                             /* 0x14 */
    float cosine;                           /* 0x18 */
    int w1C;
    VEC3 velocity;                          /* 0x20 */
    int w2C;
    VEC3 start;                             /* 0x30 */
} FlameLink;

typedef struct Flame {
    int w00, w04;
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    float sine;                             /* 0x1C */
    float cosine;                           /* 0x20 */
    FlameLink link;                         /* 0x24 */
} Flame;

typedef struct PowerupData {
    Flame *flames[5];                       /* 0x00 */
    char pad_14[0x34];
    float framesToPlayer;                   /* 0x48 */
    float framesOfPickup;                   /* 0x4C */
} PowerupData;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x224];
    struct Moby *moby;                      /* 0x260 */
    char pad_264[0x38];
    float height;                           /* 0x29C */
} PLAYER;

typedef struct PowerupContent { PLAYER *player; } PowerupContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char state;                    /* 0x45 */
    char pad_46[0xE];
    PowerupData *data;                      /* 0x54 */
    PowerupContent *content;                /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern float floorf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle);
extern void PowerupHealthVehicle_PickupBang__FP4Moby(Moby *self);
extern void PowerupHealthVehicle_DestroySphereParticles__FP4Moby(Moby *self);
extern void PLAYER_Heal__FP6PLAYER(PLAYER *player);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        Scale(v, 1.0f / sqrtf(square));
    }
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void PowerupHealthVehicle_InitGoToPlayer__FP4MobyP6PLAYER(Moby *self, PLAYER *player)
{
    PowerupData *data = self->data;
    PowerupContent *content = self->content;
    int i;

    for (i = 0; i < 5; i++) {
        Flame *flame = data->flames[i];

        if (flame != 0) {
            FlameLink *link = &flame->link;
            VEC3 direction;

            Copy(&link->start, &flame->pos);
            Sub(&direction, &player->pos, &data->flames[i]->pos);
            Normalize(&direction);
            if (i == 2) {
                Copy(&link->velocity, &G_UpVector);
            } else {
                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&link->velocity, &G_UpVector, &direction,
                    WrapAngle((float)(i - 2) * (3.14159274f / 4.0f)));
            }
            Scale(&link->velocity, 4.0f);
        }
    }
    PowerupHealthVehicle_PickupBang__FP4Moby(self);
    PowerupHealthVehicle_DestroySphereParticles__FP4Moby(self);
    PLAYER_Heal__FP6PLAYER(player);
    data->framesToPlayer = 37.0f;
    content->player = player;
    self->state = 3;
}
