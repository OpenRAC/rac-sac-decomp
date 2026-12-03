/* SCUS_976.23 0x00102AE0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00102AE0 (172 bytes linked). Recheck accesses
 * and their order before retrying.
 */

typedef struct Obj_00102AE0 Obj_00102AE0;

struct Obj_00102AE0 {
    char pad_000[0x254];
    float f254;
    char pad_258[0x8];
    float f260;
    float f264;
};

typedef struct Shorts_00102AE0 Shorts_00102AE0;

struct Shorts_00102AE0 {
    unsigned short u00;
    unsigned short u02;
    unsigned short u04;
    unsigned short u06;
};

typedef struct Vec4_00102AE0 Vec4_00102AE0;

struct Vec4_00102AE0 {
    float x;
    float y;
    float z;
    float w;
};

void func_00102AE0(Obj_00102AE0 *obj, Vec4_00102AE0 *out,
                   Shorts_00102AE0 *in, float add_x, float add_y)
{
    out[0].x = (float)in->u04 * 0.5f;
    out[0].y = 0.0f;
    out[0].z = 0.0f;
    out[0].w = 0.0f;
    out[1].x = 0.0f;
    out[1].y = -(float)in->u06 * 0.5f;
    out[1].z = 0.0f;
    out[1].w = 0.0f;
    out[2].x = 0.0f;
    out[2].y = 0.0f;
    out[2].z = -(obj->f254 * 0.0625f);
    out[2].w = 0.0f;
    out[3].x = obj->f260 + add_x;
    out[3].y = obj->f264 + add_y;
    out[3].z = obj->f254 * 0.0625f;
    out[3].w = 1.0f;
}
