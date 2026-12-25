/* OperaMothra_FacePlayer__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the mothra on the ground plane so that it faces the active player.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);

/* Gives a vector the length one on the ground plane, unless it is almost zero, and
 * returns the length it had. The local scale holds the squared length first. */
static __inline__ float NormalizeFlat(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

/* out = a - b on the ground plane */
static __inline__ void SubFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

void OperaMothra_FacePlayer__FP4Moby(Moby *self)
{
    SubFlat(&self->forward, &g_pActivePlayer->pos, &self->pos);
    NormalizeFlat(&self->forward);
    self->right.x = self->forward.z;
    self->right.z = -self->forward.x;
}
