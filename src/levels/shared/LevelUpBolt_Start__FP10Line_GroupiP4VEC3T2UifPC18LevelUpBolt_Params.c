/* LevelUpBolt_Start__FP10Line_GroupiP4VEC3T2UifPC18LevelUpBolt_Params -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a level-up bolt between two points: resets the line group, stores the
 * settings of the bolt and emits evenly spaced joints from one end to the other,
 * their number following from the distance and the density.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_07A5C8.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float field_00;   /* 0x00 */
    float field_04;   /* 0x04 */
    int field_08;     /* 0x08 */
    int field_0C;     /* 0x0C */
    float density;    /* 0x10 */
    float field_14;   /* 0x14 */
} LevelUpBolt_Params;

typedef struct {
    char pad_00[0x14];
    VEC3 *from;             /* 0x14 */
    VEC3 *to;               /* 0x18 */
    float field_1C;         /* 0x1C */
    float field_20;         /* 0x20 */
    unsigned int fadeStep;  /* 0x24 */
    int field_28;           /* 0x28 */
    int field_2C;           /* 0x2C */
    float field_30;         /* 0x30 */
    float field_34;         /* 0x34 */
    float scale;            /* 0x38 */
    unsigned char field_3C; /* 0x3C */
} LevelUpBolt;

typedef struct {
    char pad_00[0x14];
    LevelUpBolt bolt; /* 0x14 */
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

void LevelUpBolt_Start__FP10Line_GroupiP4VEC3T2UifPC18LevelUpBolt_Params(Line_Group *self, int type, VEC3 *from, VEC3 *to,
                                                                        unsigned int fadeTime, float scale,
                                                                        const LevelUpBolt_Params *params)
{
    LevelUpBolt *bolt;
    VEC3 delta;
    float length;
    float step;
    int count;
    int i;
    Line_Point point;

    Line_CreateGroup__FP10Line_Groupi(self, type);
    bolt = &self->bolt;
    bolt->from = from;
    bolt->to = to;
    bolt->field_1C = params->field_00;
    bolt->field_20 = params->field_04;
    bolt->field_30 = 0.0f;
    bolt->field_34 = params->field_14;
    bolt->scale = scale;
    bolt->field_28 = params->field_08;
    bolt->field_2C = params->field_0C;
    bolt->fadeStep = 255 / fadeTime;
    bolt->field_3C = 0;

    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    length = Normalize(&delta);
    count = (int)(length * params->density + 1.0f);
    if (count <= 1) {
        count = 2;
    }
    step = 1.0f / (float)count;
    for (i = 0; i <= count; i++) {
        point.t = (float)i * step;
        Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(self, &point, 0);
    }
}
