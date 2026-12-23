/* ElectroBall_Spawn__FP4VEC3ff17WEAPSTAT_DamageIDfP6PLAYER -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an electro ball at a position and fills in its lifetime, bolt range, damage, shock range and
 * owner. Returns the new moby, or null.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

typedef struct ElectroBall {
    struct PLAYER *player;      /* 0x00 */
    unsigned int bolts[2];      /* 0x04 */
    float boltTimers[2];        /* 0x0C */
    struct Moby *target;        /* 0x14 */
    float boltRange;            /* 0x18 */
    int pad_1C;
    int damageId;               /* 0x20 */
    float shockRange;           /* 0x24 */
} ElectroBall;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    ElectroBall *vars;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const void *m, int n);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

Moby *ElectroBall_Spawn__FP4VEC3ff17WEAPSTAT_DamageIDfP6PLAYER(VEC3 *pos, float time, float boltRange, int damageId, float shockRange, struct PLAYER *player)
{
    Moby *self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x5495B11A, 0x5495B11A, 0, 0);

    if (self != 0) {
        ElectroBall *ball;

        Copy(&self->pos, pos);
        ball = self->vars;
        ball->player = player;
        ball->boltRange = boltRange;
        ball->damageId = damageId;
        ball->shockRange = shockRange;
        self->timer = time;
    }
    return self;
}
