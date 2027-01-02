/* NefariousBomb_Launching__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the bomb of Nefarious: when it is not above the floor of the arena any more, it is put a
 * little over that floor and has landed. Else it moves by its velocity, turns its bottom along the
 * flight, falls faster, and is kept outside of the walls of the arena.
 *
 * As in the retail code, without an arena the height of the floor is never set and the test reads
 * whatever the stack holds. With one, its whole position is copied and only the height is read.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct ArenaParams {
    char pad_00[4];
    const Moby *walls;              /* 0x04 */
} ArenaParams;

typedef struct BombData {
    VEC3 velocity;                  /* 0x00 */
    VEC3 target;                    /* 0x0C */
} BombData;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    ArenaParams *params;            /* 0x54 */
    BombData *data;                 /* 0x58 */
};

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

enum { BOMB_LANDED = 2 };

#define BOMB_GRAVITY (20.0f * (1.0f / 25.0f) * (1.0f / 25.0f))

extern MobyLink g_baPActive;

extern float sqrtf(float x);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC4 *right, VEC4 *forward, const VEC4 *up);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *collection, VEC4 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC4 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

/* Leaves the result alone when the vector is too short. */
static __inline__ void Normalize(VEC4 *out, const VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.53674316e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void GetArenaPos(VEC3 *out)
{
    if (g_baPActive.moby != 0)
        Copy(out, &g_baPActive.moby->matrix.pos);
}

static __inline__ const Moby *GetArenaWalls(void)
{
    if (g_baPActive.moby == 0)
        return 0;
    return g_baPActive.moby->params->walls;
}

void NefariousBomb_Launching__FP4Moby(Moby *self)
{
    BombData *data = self->data;
    VEC3 floor;

    GetArenaPos(&floor);
    if (self->matrix.pos.y + 0.1f <= floor.y) {
        self->matrix.pos.y = floor.y + 0.1f;
        self->mode = BOMB_LANDED;
    } else {
        const Moby *walls;

        Add(&self->matrix.pos, &data->velocity);
        Normalize(&self->matrix.up, &data->velocity);
        Negate(&self->matrix.up, &self->matrix.up);
        VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&self->matrix.right, &self->matrix.forward, &self->matrix.up);
        data->velocity.y -= BOMB_GRAVITY;
        walls = GetArenaWalls();
        if (walls != 0)
            TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(walls, &self->matrix.pos);
    }
}
