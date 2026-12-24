/* FoamMissileLauncher_PlaceMissiles__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the loaded missiles in their tubes: each takes the launcher's orientation and
 * its own offset from the launcher's position. The retail code also clears the offset's
 * x before the loop, although it is always replaced before it is read.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct LauncherState {
    struct Moby *missiles[3]; /* 0x00 */
} LauncherState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    LauncherState *state; /* 0x58 */
} Moby;

extern const float D_L31_00285640[3];

static __inline__ void CopyAxis(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void FoamMissileLauncher_PlaceMissiles__FP4Moby(Moby *moby)
{
    LauncherState *state = moby->state;
    VEC3 offset;
    unsigned int i;

    offset.x = 0.0f;
    offset.y = 0.2f;
    offset.z = 0.014f;
    for (i = 0; i < 3; i++) {
        Moby *missile = state->missiles[i];

        if (missile != 0) {
            VEC4 *pos;

            CopyAxis(&missile->matrix.right, &moby->matrix.right);
            CopyAxis(&missile->matrix.forward, &moby->matrix.forward);
            CopyAxis(&missile->matrix.up, &moby->matrix.up);
            offset.x = D_L31_00285640[i];
            pos = &state->missiles[i]->matrix.pos;
            AddScaled(pos, &moby->matrix.pos, &moby->matrix.right, offset.x);
            AddScaled(pos, pos, &moby->matrix.forward, offset.y);
            AddScaled(pos, pos, &moby->matrix.up, offset.z);
        }
    }
}
