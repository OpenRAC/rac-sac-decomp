/* CasinoTourist_FacingPlayer__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the tourist looks towards the player, within 45 degrees; the
 * distance is measured on the ground plane, and the height difference is left
 * unscaled.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthXZ(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

int CasinoTourist_FacingPlayer__FP4Moby(Moby *self)
{
    VEC4 toPlayer;
    float scale;
    int facing;

    Subtract(&toPlayer, &g_pActivePlayer->pos, &self->pos);
    scale = 1.0f / LengthXZ(&toPlayer);
    toPlayer.x *= scale;
    toPlayer.z *= scale;
    facing = Dot(&toPlayer, &self->forward) > 0.707106769f;
    return facing;
}
