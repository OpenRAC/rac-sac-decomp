/* OperaLemurShot_Spawn__FPC4VEC3T0P4MobyPC4VEC4 -- 640 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws a shot of the lemur from a point at a target: the flat speed is constant,
 * the climb is what brings the arc one unit above the target.
 */

struct MobyType;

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

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct ShotState {
    VEC3 velocity;                  /* 0x00 */
    VEC3 normal;                    /* 0x0C */
    Moby *owner;                    /* 0x18 */
} ShotState;

struct Moby {
    char pad_00[0x58];
    ShotState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

extern const MATRIX4 g_identityMatrix;
extern struct MobyType *D_L18_0021426C;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid,
    const MATRIX4 *mtx, unsigned int flags, void *data);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);

/* The axes of a matrix, moved to another place. */
static __inline__ void PlaceMatrix(MATRIX4 *out, const MATRIX4 *in, const VEC3 *pos)
{
    float zx = in->row[2].x;
    float zy = in->row[2].y;
    float zz = in->row[2].z;
    float zw = in->row[2].w;
    float xx = in->row[0].x;
    float xy = in->row[0].y;
    float xz = in->row[0].z;
    float xw = in->row[0].w;
    float yx = in->row[1].x;
    float yy = in->row[1].y;
    float yz = in->row[1].z;
    float yw = in->row[1].w;
    float w = in->row[3].w;
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;

    out->row[2].x = zx;
    out->row[2].y = zy;
    out->row[2].z = zz;
    out->row[2].w = zw;
    out->row[0].x = xx;
    out->row[0].y = xy;
    out->row[0].z = xz;
    out->row[0].w = xw;
    out->row[1].x = yx;
    out->row[1].y = yy;
    out->row[1].z = yz;
    out->row[1].w = yw;
    out->row[3].w = w;
    out->row[3].x = x;
    out->row[3].y = y;
    out->row[3].z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Gives a vector a new length on the ground plane, unless it is almost zero, and
 * returns the length it had. The local scale holds the squared length first. */
static __inline__ float SetLength(VEC2 *v, float newLength)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

static __inline__ float Normalize(VEC2 *v)
{
    return SetLength(v, 1.0f);
}

void OperaLemurShot_Spawn__FPC4VEC3T0P4MobyPC4VEC4(const VEC3 *from, const VEC3 *target, Moby *owner, const VEC4 *normal)
{
    if (D_L18_0021426C != 0) {
        MATRIX4 matrix;
        Moby *shot;

        PlaceMatrix(&matrix, &g_identityMatrix, from);
        shot = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L18_0021426C, 0, &matrix, 0xFF, 0);
        if (shot != 0) {
            ShotState *state = shot->state;
            VEC2 direction;
            float distance;
            float speed;
            float time;
            float drop;

            direction.x = target->x - from->x;
            direction.y = target->z - from->z;
            distance = Normalize(&direction);
            speed = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (15.0f * (1.0f / 25.0f));
            state->velocity.x = speed * direction.x;
            state->velocity.z = speed * direction.y;
            time = distance / (MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 15.0f);
            drop = from->y + time * time * -1.5f - (target->y + 1.0f);
            state->velocity.y = drop / -time * (1.0f / 25.0f);
            Copy(&state->normal, (const VEC3 *)normal);
            state->owner = owner;
            shot->timer = 0.5f;
        }
    }
}
