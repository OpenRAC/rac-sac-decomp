/* IntersectSweptSphereWithTriangleLocal__FPfT0fPC4VEC3N23 -- 2516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a unit sphere from the origin along +z and finds where it first
 * touches a triangle: the face, then the three corners, then the three edges.
 * Gives the distance travelled and the barycentric coordinates of the contact.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

extern float sqrtf(float x);

#define EPSILON (1.0f / 1048576.0f)

static __inline__ float Min(float a, float b)
{
    float diff = __builtin_fabsf(b - a);
    float sum = a + b;
    return (sum - diff) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    float diff = __builtin_fabsf(b - a);
    float sum = a + b;
    return (sum + diff) * 0.5f;
}

/* Contact with the corner at height pz, distSq away from the axis;
 * w0 to w2 are the weights of the three corners there. */
#define TEST_CORNER(pz, distSq, w0, w1, w2)                                   \
    {                                                                         \
        float disc = 1.0f - (distSq);                                         \
        if (disc >= 0.0f) {                                                   \
            float s = (pz) - sqrtf(disc);                                     \
            if (s < best && s >= 0.0f) {                                      \
                best = s;                                                     \
                b0 = (w0);                                                    \
                b1 = (w1);                                                    \
                b2 = (w2);                                                    \
            }                                                                 \
        }                                                                     \
    }

/* Contact with the edge that starts at p and runs along e; the weights
 * are given in terms of u, the position along the edge. */
#define TEST_EDGE(px, py, pz, ex, ey, ez, distSq, w0, w1, w2)                 \
    {                                                                         \
        float flatSq = (ex) * (ex) + (ey) * (ey);                             \
        float flatDot = (ex) * (px) + (ey) * (py);                            \
        float edgeSq = flatSq + (ez) * (ez);                                  \
        float edgeDot = flatDot + (ez) * (pz);                                \
        float pointSq = (distSq) + (pz) * (pz);                               \
        float b = flatSq * (pz) - (ez) * flatDot;                             \
        float disc = b * b + flatSq * (edgeSq - edgeSq * pointSq + edgeDot * edgeDot); \
        if (disc >= 0.0f && flatSq >= EPSILON) {                              \
            float s = (b - sqrtf(disc)) / flatSq;                             \
            float u = ((ez) * s - edgeDot) / edgeSq;                          \
            if (__builtin_fabsf(s - best * 0.5f) <= best * 0.5f && __builtin_fabsf(u - 0.5f) <= 0.5f) { \
                best = s;                                                     \
                b0 = (w0);                                                    \
                b1 = (w1);                                                    \
                b2 = (w2);                                                    \
            }                                                                 \
        }                                                                     \
    }

int IntersectSweptSphereWithTriangleLocal__FPfT0fPC4VEC3N23(float *distance, float *bary, float length,
                                                            const VEC3 *v0, const VEC3 *v1, const VEC3 *v2)
{
    float halfLength = length * 0.5f;
    float x0 = v0->x, y0 = v0->y, z0 = v0->z;
    float x1 = v1->x, y1 = v1->y, z1 = v1->z;
    float x2 = v2->x, y2 = v2->y, z2 = v2->z;
    float minX = Min(x0, Min(x1, x2));
    float minY = Min(y0, Min(y1, y2));
    float minZ = Min(z0, Min(z1, z2));
    float maxX = Max(x0, Max(x1, x2));
    float maxY = Max(y0, Max(y1, y2));
    float maxZ = Max(z0, Max(z1, z2));
    float midX = (minX + maxX) * 0.5f;
    float halfX = midX - minX;
    float midY = (minY + maxY) * 0.5f;
    float halfY = midY - minY;
    float midZ = (minZ + maxZ) * 0.5f;
    float halfZ = midZ - minZ;
    float ex0, ey0, ez0;
    float ex1, ey1, ez1;
    float ex2, ey2, ez2;
    float crossX, crossY, crossZ;
    float nx, ny, nz;
    float lengthSq, scale, d;
    float best;
    float b0, b1, b2;
    float distSq0, distSq1, distSq2;

    if (__builtin_fabsf(midX) > halfX + 1.0f) {
        return 0;
    }
    if (__builtin_fabsf(midY) > halfY + 1.0f) {
        return 0;
    }
    if (__builtin_fabsf(midZ - halfLength) > halfZ + halfLength + 1.0f) {
        return 0;
    }

    ex0 = x1 - x0;
    ey0 = y1 - y0;
    ez0 = z1 - z0;
    ex2 = x0 - x2;
    ey2 = y0 - y2;
    ez2 = z0 - z2;

    crossZ = ex0 * ey2 - ey0 * ex2;
    if (crossZ < 0.0f) {
        return 0;
    }
    crossX = ey0 * ez2 - ez0 * ey2;
    crossY = ez0 * ex2 - ex0 * ez2;
    lengthSq = crossX * crossX + crossY * crossY + crossZ * crossZ;
    if (lengthSq < EPSILON) {
        return 0;
    }
    scale = sqrtf(lengthSq);
    scale = -(1.0f / scale);
    nx = crossX * scale;
    ny = crossY * scale;
    nz = crossZ * scale;
    d = -(nx * x0 + ny * y0 + nz * z0);

    if (nz > -0.001f) {
        if (__builtin_fabsf(d) >= 1.0f) {
            return 0;
        }
    } else {
        float gap, depth, push;
        float ax, ay, bx, by, cx, cy;
        float w0, w1, w2;

        if (__builtin_fabsf(d + halfLength * nz) > 1.0f - halfLength * nz) {
            return 0;
        }
        gap = 1.0f - d;
        depth = (gap - __builtin_fabsf(gap)) * 0.5f;
        push = depth + d;
        ax = x0 + push * nx;
        ay = y0 + push * ny;
        bx = x1 + push * nx;
        by = y1 + push * ny;
        cx = x2 + push * nx;
        cy = y2 + push * ny;
        w2 = ax * by - bx * ay;
        w0 = bx * cy - cx * by;
        w1 = cx * ay - ax * cy;
        if (w2 * w0 >= 0.0f && w0 * w1 >= 0.0f) {
            float inv;

            *distance = depth / nz;
            inv = w2 + w1 + w0;
            inv = 1.0f / inv;
            bary[1] = w1 * inv;
            bary[2] = w2 * inv;
            bary[0] = 1.0f - w1 * inv - w2 * inv;
            return 1;
        }
    }

    best = length;
    distSq0 = x0 * x0 + y0 * y0;
    distSq1 = x1 * x1 + y1 * y1;
    distSq2 = x2 * x2 + y2 * y2;

    TEST_CORNER(z0, distSq0, 1.0f, 0.0f, 0.0f);
    TEST_CORNER(z1, distSq1, 0.0f, 1.0f, 0.0f);
    TEST_CORNER(z2, distSq2, 0.0f, 0.0f, 1.0f);

    TEST_EDGE(x0, y0, z0, ex0, ey0, ez0, distSq0, 1.0f - u, u, 0.0f);
    ex1 = x2 - x1;
    ey1 = y2 - y1;
    ez1 = z2 - z1;
    TEST_EDGE(x1, y1, z1, ex1, ey1, ez1, distSq1, 0.0f, 1.0f - u, u);
    TEST_EDGE(x2, y2, z2, ex2, ey2, ez2, distSq2, u, 0.0f, 1.0f - u);

    if (best < length) {
        *distance = best;
        bary[0] = b0;
        bary[1] = b1;
        bary[2] = b2;
        return 1;
    }
    return 0;
}
