/* PowerupAmmo_HandleCollision__FP4MobyPC4VEC3P4VEC3T1 -- 924 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Bounces an ammo pickup off a surface: the velocity loses its part into the surface,
 * is turned sideways at random and gets half of that part back. Returns 1 when the
 * pickup is slow enough on a floor to come to rest.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct PowerupAmmoData {
    VEC3 velocity;                          /* 0x00 */
    int unk_0C;                             /* 0x0C */
} PowerupAmmoData;

typedef struct Moby {
    char pad_00[0x54];
    PowerupAmmoData *data;                  /* 0x54 */
} Moby;

extern float sqrtf(float x);
extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * 4.65661287e-10f * range + min;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int PowerupAmmo_HandleCollision__FP4MobyPC4VEC3P4VEC3T1(Moby *self, const VEC3 *from, VEC3 *to, const VEC3 *normal)
{
    PowerupAmmoData *data = self->data;
    VEC3 *velocity = &data->velocity;
    float into = -Dot(normal, velocity);
    VEC3 side;
    float speed;
    float square;

    if (into < 0.0f) {
        return 0;
    }
    if (normal->y >= 0.7f && velocity->y < 0.0f
        && (velocity->y >= -1.2f * (1.0f / 25.0f) || into * 0.5f >= -1.2f * (1.0f / 25.0f))
        && velocity->x * velocity->x + velocity->z * velocity->z < 1.5625f) {
        return 1;
    }
    AddScaled(velocity, normal, into);
    Scale(velocity, 0.95f);
    Cross(&side, normal, velocity);
    speed = Length(velocity);
    square = Dot(&side, &side);
    if (square > 1e-5f * 1e-5f) {
        float turn;

        Scale(&side, 1.0f / sqrtf(square));
        turn = RandomRange(-0.8f, 0.8f);
        Scale(velocity, 1.0f - __builtin_fabsf(turn));
        AddScaled(velocity, &side, speed * turn);
    } else {
        data->unk_0C = 0;
    }
    AddScaled(velocity, normal, into * 0.5f);
    return 0;
}
