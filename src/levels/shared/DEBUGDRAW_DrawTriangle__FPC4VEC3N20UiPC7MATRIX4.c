/* DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4 -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the corners and the colour of a debug triangle, moved by the matrix
 * when there is one. Nothing is drawn in the retail build.
 * The copies of the corners and the colour are never read; the retail code makes
 * them all the same.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } f;
} AVec3;

typedef struct APERGBA {
    unsigned char c[4];
} APERGBA;

struct MATRIX4;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const struct MATRIX4 *m, const VEC3 *v);
extern void SetARGB__7ApeRGBAUi(APERGBA *self, unsigned int argb);

static __inline__ u128 MakeVec(const VEC3 *v)
{
    AVec3 out;

    out.f.x = v->x;
    out.f.y = v->y;
    out.f.z = v->z;
    return out.q;
}

static __inline__ void Triangle(const VEC3 *a, const VEC3 *b, const VEC3 *c, unsigned int argb)
{
    AVec3 first;

    first.q = MakeVec(a);
    {
        AVec3 second;

        second.q = MakeVec(b);
        {
            AVec3 third;

            third.q = MakeVec(c);
            {
                APERGBA color;

                SetARGB__7ApeRGBAUi(&color, argb);
            }
        }
    }
}

void DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(const VEC3 *a, const VEC3 *b, const VEC3 *c, unsigned int argb, const struct MATRIX4 *m)
{
    AVec3 ta, tc, tb;

    if (m != 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&ta, m, a);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&tc, m, c);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&tb, m, b);
        Triangle((const VEC3 *)&ta, (const VEC3 *)&tc, (const VEC3 *)&tb, argb);
    } else {
        Triangle(a, b, c, argb);
    }
}
