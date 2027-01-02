/* PowerupHealthVehicle_UpdateGoToPlayer__FP4Moby -- 744 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the flames of a health pickup to the player along a curve, leaves a trail
 * behind them and starts the pickup effect when the time is over.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PowerupHealth_UpdateGoToPlayer__FP4Moby_L03.c.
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

extern const VEC3 G_ZeroVector;

extern void SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(unsigned int system, const VEC3 *pos,
    const VEC3 *velocity, float drag, float size, unsigned int color, unsigned int colorEnd, float life, float spin,
    float sizeEnd, void *mtx, int blend, unsigned int flags);

extern void PowerupHealthVehicle_PlayerPickup__FP4MobyP6PLAYER(Moby *self, PLAYER *player);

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

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

/* Offset of a point from the position of an object. */
static __inline__ void ToLocal(VEC3 *out, const VEC3 *point, const Moby *moby)
{
    out->x = point->x - moby->pos.x;
    out->y = point->y - moby->pos.y;
    out->z = point->z - moby->pos.z;
}

/* Point of a quadratic curve through three control points. */
static __inline__ void Curve(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float s = 1.0f - t;

    out->x = a->x * (s * s) + b->x * 2.0f * s * t + c->x * (t * t);
    out->y = a->y * (s * s) + b->y * 2.0f * s * t + c->y * (t * t);
    out->z = a->z * (s * s) + b->z * 2.0f * s * t + c->z * (t * t);
}

void PowerupHealthVehicle_UpdateGoToPlayer__FP4Moby(Moby *self)
{
    PowerupData *data = self->data;
    PLAYER *player = self->content->player;
    float t = 1.0f - data->framesToPlayer / 37.0f;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        Flame *flame = data->flames[i];

        if (flame != 0) {
            VEC3 middle;
            VEC3 end;
            VEC3 pos;

            Sub(&middle, &self->pos, &flame->link.start);
            Scale(&middle, 0.5f);
            Add(&middle, &flame->link.start);
            Add(&middle, &flame->link.velocity);
            Copy(&end, &player->pos);
            end.y += player->height;
            Curve(&pos, &flame->link.start, &middle, &end, t);
            ToLocal(&flame->link.offset, &pos, self);
            Copy(&data->flames[i]->pos, &pos);
            SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(1, &data->flames[i]->pos, &G_ZeroVector,
                0.0f, 0.05f, 0xFFFF8080, 0xFF8080, 1.0f, 0.0f, 0.05f, 0, 3, 0x108);
        }
    }
    data->framesToPlayer -= 1.0f;
    if (data->framesToPlayer <= 0.0f) {
        PowerupHealthVehicle_PlayerPickup__FP4MobyP6PLAYER(self, player);
    }
}
