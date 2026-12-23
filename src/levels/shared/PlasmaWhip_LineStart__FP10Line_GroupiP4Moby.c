/* PlasmaWhip_LineStart__FP10Line_GroupiP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the whip line group for its owner and emits 19 evenly spaced joints.
 */

typedef struct Moby Moby;

typedef struct Line_Point {
    float t;
} Line_Point;

typedef struct Line_Group {
    char pad_00[0x14];
    Moby *owner; /* 0x14 */
    int unk_18;
} Line_Group;

extern void Line_CreateGroup__FP10Line_Groupi(Line_Group *group, int type);
extern void Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(Line_Group *group, const Line_Point *point, int last);

void PlasmaWhip_LineStart__FP10Line_GroupiP4Moby(Line_Group *group, int type, Moby *owner)
{
    unsigned int i;

    Line_CreateGroup__FP10Line_Groupi(group, type);
    group->owner = owner;
    group->unk_18 = 0;
    for (i = 0; i < 19; i++) {
        Line_Point point = {(float)i * (1.0f / 18.0f)};

        Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(group, &point, 0);
    }
}
