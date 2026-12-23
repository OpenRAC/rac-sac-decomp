/* RIBBON_MoveEndpointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypefb_v -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the end of a ribbon to a point. The last joint follows the point while it
 * stays close to the joint before it; otherwise a new joint is added.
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

/* A particle group is a list of blocks that starts and ends on the group itself. */
typedef struct JointBlock {
    struct JointBlock *previous;            /* 0x00 */
    struct JointBlock *next;                /* 0x04 */
    RIBBON_Linear2DFLPJoint *joints;             /* 0x08 */
    u16 first;                              /* 0x0C */
    u16 count;                              /* 0x0E */
} JointBlock;

typedef struct PointType {
    VEC3 position;                          /* 0x00 */
} PointType;

struct Settings;

typedef struct Group {
    JointBlock blocks;                      /* 0x00 */
    char pad_10[4];
    const struct Settings *settings;        /* 0x14 */
} Group;

extern void RIBBON_EmitJointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypeb_v(Group *group, const PointType *point, int startNew);
extern void RIBBON_SetJoint__FP23RIBBON_Linear2DFLPJointPC23RIBBON_Linear2DFLPPointfPC23RIBBON_Linear2DSettings(RIBBON_Linear2DFLPJoint *joint, const PointType *point, float time,
    const struct Settings *settings);

/* The particle that lies `back` places before the last one of a group, or none. */
static __inline__ void *GetParticleFromEnd(Group *group, int back, int stride)
{
    JointBlock *block;

    for (block = group->blocks.previous; block != &group->blocks; block = block->previous) {
        int fromEnd = back + 1;
        int index = block->count - fromEnd;

        if (index >= 0)
            return (char *)block->joints + (block->first + index) * stride;
        back -= block->count;
    }
    return 0;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void RIBBON_MoveEndpointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypefb_v(Group *group, const PointType *point, float minDistanceSquared, int startNew)
{
    const RIBBON_Linear2DFLPJoint *anchor;

    if (startNew) {
        RIBBON_EmitJointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypeb_v(group, point, startNew);
        return;
    }
    anchor = GetParticleFromEnd(group, 1, sizeof(RIBBON_Linear2DFLPJoint));
    if (anchor == 0 || DistanceSquared(&point->position, &anchor->position) >= minDistanceSquared) {
        RIBBON_EmitJointTemplate__H1Z32RIBBON_Linear2DFlatLocalPosGroup_PX01PCQ2X019PointTypeb_v(group, point, startNew);
    } else {
        JointBlock *block = group->blocks.previous;
        int last = block->first + block->count - 1;

        RIBBON_SetJoint__FP23RIBBON_Linear2DFLPJointPC23RIBBON_Linear2DFLPPointfPC23RIBBON_Linear2DSettings(&block->joints[last], point, 1.0f, group->settings);
    }
}
