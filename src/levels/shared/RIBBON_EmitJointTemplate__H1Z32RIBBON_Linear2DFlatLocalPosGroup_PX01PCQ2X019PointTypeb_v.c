/* RIBBON_EmitJointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypeb_v -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a joint to a ribbon at a point. When the ribbon has to be broken first,
 * the last joint is closed and the new piece is opened with joints of no width.
 */

typedef unsigned short u16;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RIBBON_Linear2DFLPJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    float rest[8];                          /* 0x10 */
} RIBBON_Linear2DFLPJoint;

typedef struct JointBlock {
    char pad_00[8];
    RIBBON_Linear2DFLPJoint *joints;                            /* 0x08 */
    u16 first;                              /* 0x0C */
    u16 count;                              /* 0x0E */
} JointBlock;

struct PointType;
struct Settings;

/* A particle group: a list of blocks that starts and ends on the group itself. */
typedef struct Group {
    JointBlock *tail;                       /* 0x00 */
    struct Group *next;                     /* 0x04 */
    char pad_08[0xC];
    const struct Settings *settings;        /* 0x14 */
} Group;

extern RIBBON_Linear2DFLPJoint *PAR_Emit__FPiP9PAR_Groupi(int *count, Group *group, int wanted);
extern void RIBBON_SetDegenerateJoint__FP23RIBBON_Linear2DFLPJointPC4VEC3f(RIBBON_Linear2DFLPJoint *joint, const VEC3 *position, float time);

extern void RIBBON_SetJoint__FP23RIBBON_Linear2DFLPJointPC23RIBBON_Linear2DFLPPointfPC23RIBBON_Linear2DSettings(RIBBON_Linear2DFLPJoint *joint, const struct PointType *point, float time,
    const struct Settings *settings);

void RIBBON_EmitJointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypeb_v(Group *group, const struct PointType *point, int startNew)
{
    if (startNew && group->next != group) {
        JointBlock *block = group->tail;
        int index = block->first + block->count - 1;
        const RIBBON_Linear2DFLPJoint *last = &block->joints[index];
        float time = last->time;
        VEC3 position = last->position;
        int closed;
        int opened;
        RIBBON_Linear2DFLPJoint *end = PAR_Emit__FPiP9PAR_Groupi(&closed, group, 1);
        RIBBON_Linear2DFLPJoint *start;

        if (closed == 0) {
            return;
        }
        RIBBON_SetDegenerateJoint__FP23RIBBON_Linear2DFLPJointPC4VEC3f(end, &position, time);
        start = PAR_Emit__FPiP9PAR_Groupi(&opened, group, 1);
        if (opened == 0) {
            return;
        }
        RIBBON_SetDegenerateJoint__FP23RIBBON_Linear2DFLPJointPC4VEC3f(start, (const VEC3 *)point, 1.0f);
    }
    {
        int count;
        RIBBON_Linear2DFLPJoint *joint = PAR_Emit__FPiP9PAR_Groupi(&count, group, 1);

        if (count != 0) {
            RIBBON_SetJoint__FP23RIBBON_Linear2DFLPJointPC23RIBBON_Linear2DFLPPointfPC23RIBBON_Linear2DSettings(joint, point, 1.0f, group->settings);
        }
    }
}
