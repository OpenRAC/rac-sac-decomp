/* ExpatGuard_CheckWorthWalkingTo__FP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the guard's place beside the Kingpin is far enough away to walk to:
 * a place in front of the guard counts from half a unit on, one behind it from 1.75.
 * The height of the normalized direction is stored but never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct GuardData {
    char pad_00[0x24];
    Moby *kingpin;                  /* 0x24 */
    char pad_28[0x28];
    float offsetX;                  /* 0x50 */
    float offsetZ;                  /* 0x54 */
} GuardData;

struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GuardData *data;                /* 0x58 */
};

extern float sqrtf(float x);
extern void Kingpin_GetWalkMat__FP4MobyP7MATRIX4(Moby *kingpin, MATRIX4 *out);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);

static __inline__ void Set(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f)
        return 0;
    Scale(v, 1.0f / sqrtf(square));
    return 1;
}

int ExpatGuard_CheckWorthWalkingTo__FP4Moby(Moby *moby)
{
    GuardData *data = moby->data;
    VEC4 place;
    MATRIX4 walk;
    VEC3 dir;

    Set(&place, data->offsetX, 0.0f, data->offsetZ, 1.0f);
    Kingpin_GetWalkMat__FP4MobyP7MATRIX4(data->kingpin, &walk);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&place, &walk, &place);
    Subtract(&dir, &place, &moby->pos);
    if (Normalize(&dir)) {
        float ahead = moby->forward.x * dir.x + moby->forward.z * dir.z;
        float dx = place.x - moby->pos.x;
        float dz = place.z - moby->pos.z;
        float square = dx * dx + dz * dz;

        if (ahead > 0.0f) {
            if (square > 0.25f)
                return 1;
        } else if (square > 3.0625f) {
            return 1;
        }
    }
    return 0;
}
