/* func_L01_1932D0 -- 1344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first time, up to a limit, at which a sphere that moves with
 * constant acceleration touches one triangle. It tests the face plane first
 * and accepts that contact when it lies inside the three edge planes;
 * otherwise it tests the corners and then the edges that the clip plane does
 * not exclude and keeps the earliest hit. It stores the time and the contact
 * point and returns 1, or returns 0 when there is no contact.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1178A0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 normal;
    float distance;
} Plane;

typedef struct {
    unsigned short index[3];
    char pad_06[2];
    Plane face;
    Plane edges[3];
} Face;

extern float sqrtf(float x);
extern int IntersectParabolaWithPlane__FPfPC4VEC3N21fT1f(float *time, Vec3 *point, Vec3 *velocity, Vec3 *acceleration, float limit, Vec3 *normal, float offset);
extern int IntersectParabolaWithSphere__FPfPC4VEC3N21fT1f(float *time, Vec3 *point, Vec3 *velocity, Vec3 *acceleration, float limit, Vec3 *center, float radius);
extern int IntersectParabolaWithInfiniteCapsule__FPfT0PC4VEC3N22fT2T2f(float *time, float *height, Vec3 *point, Vec3 *velocity, Vec3 *acceleration, float limit, Vec3 *origin, Vec3 *axis, float radius);

static __inline__ void Set3(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(Dot3(v, v));
}

static __inline__ void Scale(Vec3 *d, float s, const Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    Set3(d, a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    Set3(d, a->x + b->x * s, a->y + b->y * s, a->z + b->z * s);
}

static __inline__ int Report(float *time, Vec3 *contact, float t, float x, float y, float z)
{
    *time = t;
    Set3(contact, x, y, z);
    return 1;
}

int func_L01_1932D0(float *time, Vec3 *contact, Vec3 *position, Vec3 *velocity, Vec3 *acceleration, Vec3 *clip, Face *face,
                Vec3 *vertices, float radius, float limit, float offset)
{
    Vec3 hit;
    float t;
    float best;
    float x, y, z;
    int outside;
    int bit;
    int i, j, k, n;

    if (!IntersectParabolaWithPlane__FPfPC4VEC3N21fT1f(&t, position, velocity, acceleration, limit, &face->face.normal, face->face.distance - radius)) {
        return 0;
    }
    {
        float px = position->x;
        float py = position->y;
        float pz = position->z;
        float vx = velocity->x;
        float vy = velocity->y;
        float vz = velocity->z;
        float ax = acceleration->x;
        float ay = acceleration->y;
        float az = acceleration->z;
        x = px + vx * t + ax * 0.5f * (t * t);
        y = py + vy * t + ay * 0.5f * (t * t);
        z = pz + vz * t + az * 0.5f * (t * t);
    }
    {
        float a = face->edges[0].normal.x * x + face->edges[0].normal.y * y + face->edges[0].normal.z * z + face->edges[0].distance;
        float b = face->edges[1].normal.x * x + face->edges[1].normal.y * y + face->edges[1].normal.z * z + face->edges[1].distance;
        float c = face->edges[2].normal.x * x + face->edges[2].normal.y * y + face->edges[2].normal.z * z + face->edges[2].distance;

        if (a <= 0.0f && b <= 0.0f && c <= 0.0f) {
            return Report(time, contact, t, x - face->face.normal.x * radius, y - face->face.normal.y * radius, z - face->face.normal.z * radius);
        }
    }
    outside = 0;
    bit = 1;
    for (k = 0; k < 3; k++) {
        float distance = Dot3(clip, &vertices[face->index[k]]) + offset;

        if (distance < -radius) {
            outside |= bit;
        }
        bit <<= 1;
        if (distance > radius) {
            outside |= bit;
        }
        bit <<= 1;
    }
    best = 1.0000000150474662e+30f;
    for (n = 0; n < 3; n++) {
        if (((outside >> (n * 2)) & 3) == 0) {
            float when;
            Vec3 *corner = &vertices[face->index[n]];

            if (IntersectParabolaWithSphere__FPfPC4VEC3N21fT1f(&when, position, velocity, acceleration, limit, corner, radius) && when < best) {
                best = when;
                hit = *corner;
            }
        }
    }
    j = 2;
    for (i = 0; i < 3; i++) {
        if (((outside >> (j * 2)) & (outside >> (i * 2)) & 3) == 0) {
            Vec3 edge;
            Vec3 axis;
            float when;
            float along;
            float length;
            Vec3 *to = &vertices[face->index[i]];
            Vec3 *from = &vertices[face->index[j]];

            Sub3(&edge, to, from);
            length = Length(&edge);
            Scale(&axis, 1.0f / length, &edge);
            if (IntersectParabolaWithInfiniteCapsule__FPfT0PC4VEC3N22fT2T2f(&when, &along, position, velocity, acceleration, limit, from, &axis, radius)) {
                if (along >= 0.0f && along <= length && when < best) {
                    best = when;
                    AddScaled(&hit, from, &axis, along);
                }
            }
        }
        j = i;
    }
    if (best != 1.0000000150474662e+30f) {
        *time = best;
        *contact = hit;
        return 1;
    }
    return 0;
}
