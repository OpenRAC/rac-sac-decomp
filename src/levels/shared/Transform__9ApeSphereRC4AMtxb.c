/* Transform__9ApeSphereRC4AMtxb -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the sphere centre by a matrix; when asked, also scales the radius by the largest axis scale of the matrix.
 */

typedef int bool;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AMtx AMtx;

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct ApeSphere {
    AVec3 center;
} ApeSphere;

extern void Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *matrix);
extern void CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *out);

void Transform__9ApeSphereRC4AMtxb(ApeSphere *self, const AMtx *matrix, bool scale)
{
    AVec3 v;
    AVec3 s;
    float m;

    *(u128 *)&v = *(u128 *)&self->center;
    Mul__5AVec3RC4AMtx(&v, matrix);
    self->center.x = v.x;
    self->center.y = v.y;
    self->center.z = v.z;
    if (scale) {
        CalcScale__C4AMtxR5AVec3(matrix, &s);
        m = (s.x - s.y >= 0.0f) ? s.x : s.y;
        m = (s.z - m >= 0.0f) ? s.z : m;
        self->center.w *= m;
    }
}
