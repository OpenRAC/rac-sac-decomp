/* RunFromPlayer__21CasinoTouristHysteric -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the tourist to a point five units away from the player, or in a random
 * direction when both stand on the same spot.
 * The fourth component of the target is set to zero but never read; the retail code
 * performs this store too.
 */

typedef struct VEC3 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
    float w;            /* 0x0C */
} VEC4;

typedef struct Navigate Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;           /* 0x30 */
    char pad_40[0x14];
    Navigate *nav;      /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;           /* 0x30 */
} PLAYER;

typedef struct TouristOwner {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} TouristOwner;

typedef struct CasinoTouristHysteric {
    char pad_00[4];
    TouristOwner *owner; /* 0x04 */
} CasinoTouristHysteric;

extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern int rand(void);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float seedA, float seedB);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

/* Scales a vector to the given length; fails when it is too short. */
static __inline__ unsigned char SetLength(VEC4 *out, const VEC4 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367432e-07f) {
        return 0;
    }
    scale = length / sqrtf(len2);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

static __inline__ void SubtractFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void AddFlat(VEC4 *out, const VEC4 *v)
{
    out->x += v->x;
    out->z += v->z;
}

void RunFromPlayer__21CasinoTouristHysteric(CasinoTouristHysteric *self)
{
    PLAYER *player = g_pActivePlayer;
    Navigate *nav = self->owner->moby->nav;
    VEC4 target;

    target.w = 0.0f;
    target.y = self->owner->moby->pos.y;
    SubtractFlat(&target, &self->owner->moby->pos, &player->pos);
    if (!SetLength(&target, &target, 5.0f)) {
        MU_RandSeedDirectionVec3__FP4VEC3ff((VEC3 *)&target, rand(), rand());
    }
    AddFlat(&target, &self->owner->moby->pos);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(nav, (const VEC3 *)&target, 1);
}
