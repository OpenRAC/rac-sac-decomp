/* Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a line between two points: resets the line group, stores the settings
 * of the line and emits evenly spaced joints from one end to the other, their
 * number following from the distance and the density.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_108B78.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float field_00; /* 0x00 */
    int field_04;   /* 0x04 */
    float density;  /* 0x08 */
    float field_0C; /* 0x0C */
    float field_10; /* 0x10 */
} Line_Params;

typedef struct {
    const VEC3 *from; /* 0x00 */
    const VEC3 *to;   /* 0x04 */
    float field_08;   /* 0x08 */
    float field_0C;   /* 0x0C */
    float field_10;   /* 0x10 */
    float field_14;   /* 0x14 */
    int field_18;     /* 0x18 */
} Line;

typedef struct {
    char pad_00[0x14];
    Line line;              /* 0x14 */
    char pad_30[0x5C - 0x30];
    unsigned char field_5C; /* 0x5C */
} Line_Group;

typedef struct {
    float t; /* 0x00 */
} Line_Point;

extern float sqrtf(float x);
extern void Line_CreateGroup__FP10Line_Groupi(Line_Group *self, int type);
extern void Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(Line_Group *self, const Line_Point *point, int last);

static __inline__ float Normalize(VEC3 *v)
{
    float square;
    float length;
    float inverse;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *self, int type, const VEC3 *from, const VEC3 *to,
                                                        const Line_Params *params)
{
    Line *line;
    VEC3 delta;
    float length;
    float step;
    int count;
    int i;
    Line_Point point;

    Line_CreateGroup__FP10Line_Groupi(self, type);
    line = &self->line;
    line->from = from;
    line->to = to;
    line->field_18 = params->field_04;
    line->field_08 = params->field_00;
    line->field_0C = 0.0f;
    line->field_10 = params->field_0C;
    line->field_14 = params->field_10;

    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    length = Normalize(&delta);
    count = (int)(length * params->density + 1.0f);
    if (count <= 0) {
        count = 1;
    }
    step = 1.0f / (float)count;
    for (i = 0; i <= count; i++) {
        point.t = (float)i * step;
        Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(self, &point, 0);
    }
    self->field_5C = 0;
}
