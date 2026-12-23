/* BendyLine_Start__FP10Line_GroupiPC4VEC3iPC15BendyLineParamsUi -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a bendy line along the given points and emits one evenly spaced joint
 * for each of them.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct BendyLineParams BendyLineParams;

typedef struct Line_Point {
    float along;                            /* 0x00: 0 at the start, 1 at the end */
} Line_Point;

typedef struct Line_Settings {
    const VEC3 *points;                     /* 0x00 */
    int count;                              /* 0x04 */
    const BendyLineParams *config;          /* 0x08 */
    float scroll;                           /* 0x0C */
    unsigned int color;                     /* 0x10 */
} Line_Settings;

typedef struct Line_Group {
    char pad_00[0x14];
    Line_Settings line;                     /* 0x14 */
} Line_Group;

extern void Line_CreateGroup__FP10Line_Groupi(Line_Group *group, int type);
extern void Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(Line_Group *group, const Line_Point *point, int last);

void BendyLine_Start__FP10Line_GroupiPC4VEC3iPC15BendyLineParamsUi(Line_Group *group, int type, const VEC3 *points,
    int count, const BendyLineParams *config, unsigned int color)
{
    Line_Settings *line;
    float step;
    int i;

    Line_CreateGroup__FP10Line_Groupi(group, type);
    line = &group->line;
    line->points = points;
    line->config = config;
    line->color = color;
    line->count = count;
    line->scroll = 0.0f;
    step = 1.0f / (float)(count - 1);
    for (i = 0; i < count; i++) {
        Line_Point point = {(float)i * step};

        Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(group, &point, 0);
    }
}
