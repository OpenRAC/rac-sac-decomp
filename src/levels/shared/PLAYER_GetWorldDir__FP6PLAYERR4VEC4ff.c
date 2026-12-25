/* PLAYER_GetWorldDir__FP6PLAYERR4VEC4ff -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a stick offset into a unit direction in the world: the offset is taken along
 * the first and third rows of the camera matrix (or of the identity matrix when no
 * camera has been updated), the part along the up row is removed and the rest is
 * normalized. A zero offset leaves the direction alone.
 * The player is not used, and the three temporary vectors are stored without being
 * read again. The camera flag is tested twice, once for the choice and once for the
 * matrix itself.
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct PLAYER PLAYER;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);

static __inline__ const MATRIX4 *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *a, float k)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = Dot(v, v);
    float inv;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        inv = 1.0f / sqrtf(lengthSq);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void PLAYER_GetWorldDir__FP6PLAYERR4VEC4ff(PLAYER *self, VEC4 *dir, float x, float z)
{
    const MATRIX4 *m;
    VEC4 right;
    VEC4 forward;
    VEC4 up;

    if (x != 0.0f || z != 0.0f) {
        if (CamMatrix() != 0) {
            m = CamMatrix();
        } else {
            m = &g_identityMatrix;
        }
        Scale(&right, &m->row[0], x);
        Scale(&forward, &m->row[2], z);
        Add(dir, &right, &forward);
        Scale(&up, &m->row[1], Dot(dir, &m->row[1]));
        Sub(dir, dir, &up);
        Normalize(dir);
    }
}
