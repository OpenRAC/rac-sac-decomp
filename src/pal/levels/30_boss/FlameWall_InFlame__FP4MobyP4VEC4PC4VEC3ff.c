/* FlameWall_InFlame__FP4MobyP4VEC4PC4VEC3ff -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether a point lies in the burning arc of the wall: inside the circle
 * around the centre, not inside the same circle moved back by 19/50, and between
 * the first and the last flame. Gives the centre of the arc at the height of the
 * wall. The angle is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct FlameCard {
    VEC3 pos;                               /* 0x00 */
    float size;                             /* 0x0C */
    char pad_10[0x14];
    float fullSize;                         /* 0x24 */
    char pad_28[0xC];
} FlameCard;

typedef struct FlameWallState {
    FlameCard flames[8];                    /* 0x000 */
    float numFlames;                        /* 0x1A0 */
} FlameWallState;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;
    char pad_40[0x18];
    FlameWallState *state;                  /* 0x58 */
} Moby;

/* out = a + b * scale on the ground plane */
static __inline__ void AddScaledXZ(VEC4 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void SubXZ(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float DotXZ(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

int FlameWall_InFlame__FP4MobyP4VEC4PC4VEC3ff(Moby *self, VEC4 *center, const VEC3 *point, float radius, float angle)
{
    FlameWallState *state = self->state;
    float back = -radius;
    VEC4 previous;
    VEC2 side;

    center->w = 1.0f;
    AddScaledXZ(center, &self->pos, &self->forward, back);
    center->y = self->pos.y;
    radius *= radius;                       /* squared from here on */
    if (DistanceSquaredXZ(point, center) > radius)
        return 0;
    AddScaledXZ(&previous, &self->pos, &self->forward, back - 19.0f * (1.0f / 50.0f));
    if (DistanceSquaredXZ(point, &previous) < radius)
        return 0;
    SubXZ(&side, point, &state->flames[0].pos);
    if (DotXZ(&side, &self->right) < 0.0f)
        return 0;
    SubXZ(&side, point, &state->flames[7].pos);
    if (DotXZ(&side, &self->right) > 0.0f)
        return 0;
    return 1;
}
