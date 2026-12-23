/* func_L01_05E698 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the sphere around a run of shapes: the first one's sphere, grown to hold
 * the sphere of each of the others.
 */

/* One collision shape; only its size matters here. */
typedef struct Shape {
    char pad_00[0x28];
} Shape;

typedef struct Sphere {
    float x, y, z;
    float radius;                           /* 0x0C */
} Sphere;

extern void func_L01_05E580(Sphere *out, const Shape *shape);
extern void func_L01_05E370(Sphere *sphere, const Sphere *center, float radius);

void func_L01_05E698(Sphere *out, const Shape *shape, int count)
{
    const Shape *end = shape + count;
    Sphere sphere;

    func_L01_05E580(out, shape);
    shape++;
    while (shape != end) {
        func_L01_05E580(&sphere, shape);
        shape++;
        func_L01_05E370(out, &sphere, sphere.radius);
    }
}
