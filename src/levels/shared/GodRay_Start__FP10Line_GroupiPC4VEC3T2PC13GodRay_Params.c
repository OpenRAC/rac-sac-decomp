/* GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the line group of a light ray, stores its end points and settings,
 * and emits evenly spaced joints from one end to the other.
 * As in the retail code, the direction is normalized although it is not used
 * afterwards, and a ray without extent reads its length back from the field that
 * was just cleared.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1099B8.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GodRay_Params {
    float unk_00;
    float unk_04;
    int unk_08;
    int unk_0C;
    float density; /* 0x10 */
    float unk_14;
    float unk_18;
} GodRay_Params;

typedef struct GodRay {
    VEC3 *start;  /* 0x00 */
    VEC3 *end;    /* 0x04 */
    float unk_08;
    float unk_0C;
    float length; /* 0x10 */
    float unk_14;
    float unk_18;
    int unk_1C;
    int unk_20;
} GodRay;

typedef struct Line_Group {
    char pad_00[0x14];
    GodRay ray; /* 0x14 */
} Line_Group;

typedef struct Line_Point {
    float t; /* 0x00 */
} Line_Point;

extern float sqrtf(float x);
extern void Line_CreateGroup__FP10Line_Groupi(Line_Group *group, int type);
extern void Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(Line_Group *group, Line_Point *point, int flag);

void GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(Line_Group *group, int type, VEC3 *start, VEC3 *end, GodRay_Params *params)
{
    GodRay *ray;
    VEC3 delta;
    float squared, length, scale, root, step;
    int count, i;

    Line_CreateGroup__FP10Line_Groupi(group, type);
    group->ray.start = start;
    ray = &group->ray;
    ray->end = end;
    ray->unk_08 = params->unk_00;
    ray->unk_0C = params->unk_04;
    ray->length = 0.0f;
    ray->unk_14 = params->unk_14;
    ray->unk_18 = params->unk_18;
    ray->unk_1C = params->unk_08;
    ray->unk_20 = params->unk_0C;
    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (squared < 9.5367431640625e-07f) {
        length = ray->length;
    } else {
        root = sqrtf(squared);
        scale = 1.0f / root;
        length = root;
        delta.x = delta.x * scale;
        delta.y = delta.y * scale;
        delta.z = delta.z * scale;
    }
    count = (int)(length * params->density + 1.0f);
    if (count <= 1)
        count = 2;
    step = 1.0f / (float)count;
    for (i = 0; i <= count; i++) {
        Line_Point point;

        point.t = (float)i * step;
        Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(group, &point, 0);
    }
}
