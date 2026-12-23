/* func_L16_0E2870 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spreads the object's scaled extent around its position into the two end
 * points of the linked segment.
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_141690.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct { char pad00[0x0C]; Vec3 a; char pad18[8]; Vec3 b; } Seg;
typedef struct { char pad00[8]; Seg *seg; } Link;
typedef struct { char pad00[0x20]; Vec3 half; char pad2C[4]; Vec3 pos; char pad3C[0x1C]; Link *link; } Obj;

static __inline__ float GetX(const Vec3 *v) { return v->x; }
static __inline__ float GetY(const Vec3 *v) { return v->y; }
static __inline__ float GetZ(const Vec3 *v) { return v->z; }

static __inline__ void Scale3(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *d, float k)
{
    out->x = GetX(a) + GetX(d) * k;
    out->y = GetY(a) + GetY(d) * k;
    out->z = GetZ(a) + GetZ(d) * k;
}

void func_L16_0E2870(Obj *o)
{
    Vec3 d;
    Seg *s = o->link->seg;

    Scale3(&d, &o->half, 0.375f);
    AddScaled(&s->a, &o->pos, &d, 1.0f);
    AddScaled(&s->b, &o->pos, &d, -1.0f);
}
