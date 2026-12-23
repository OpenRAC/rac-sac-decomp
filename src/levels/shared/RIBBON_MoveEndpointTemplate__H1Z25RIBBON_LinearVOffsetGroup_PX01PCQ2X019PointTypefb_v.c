/* RIBBON_MoveEndpointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypefb_v -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the end of a ribbon to a point. A new joint is added when a break is
 * asked for or when the point is far enough from the joint before the last;
 * otherwise the last joint is set again at the point.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RIBBON_EmitJointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypeb_v.c.
 */

typedef unsigned short u16;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RIBBON_LinearVOffsetJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    float rest[4];                          /* 0x10 */
} RIBBON_LinearVOffsetJoint;

/* A block of particles, linked from the newest to the oldest. */
typedef struct ParticleBlock {
    struct ParticleBlock *previous;         /* 0x00 */
    struct ParticleBlock *next;             /* 0x04 */
    void *particles;                        /* 0x08 */
    u16 first;                              /* 0x0C */
    u16 count;                              /* 0x0E */
} ParticleBlock;

struct PointType;
struct Settings;

/* A particle group: a list of blocks that starts and ends on the group itself. */
typedef struct Group {
    ParticleBlock *tail;                    /* 0x00 */
    ParticleBlock *head;                    /* 0x04 */
    char pad_08[0xC];
    const struct Settings *settings;        /* 0x14 */
} Group;

extern void RIBBON_EmitJointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypeb_v(Group *group, const struct PointType *point, int startNew);
extern void RIBBON_SetJoint__FP25RIBBON_LinearVOffsetJointPC25RIBBON_LinearVOffsetPointfPC21RIBBON_LinearSettings(RIBBON_LinearVOffsetJoint *joint, const struct PointType *point, float time,
    const struct Settings *settings);

/* Returns the particle that lies the given number of places before the newest one. */
static __inline__ void *ParticleFromEnd(Group *group, int back, int size)
{
    ParticleBlock *block;

    for (block = group->tail; block != (ParticleBlock *)group; block = block->previous) {
        int needed = back + 1;
        int index = block->count - needed;

        if (index >= 0) {
            return (char *)block->particles + (block->first + index) * size;
        }
        back -= block->count;
    }
    return 0;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

void RIBBON_MoveEndpointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypefb_v(Group *group, const struct PointType *point, float spacing, int startNew)
{
    if (startNew) {
        RIBBON_EmitJointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypeb_v(group, point, startNew);
    } else {
        ParticleBlock *block = group->tail;
        RIBBON_LinearVOffsetJoint *before = ParticleFromEnd(group, 1, sizeof(RIBBON_LinearVOffsetJoint));

        if (before == 0 || DistanceSquared((const VEC3 *)point, &before->position) >= spacing) {
            RIBBON_EmitJointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypeb_v(group, point, startNew);
        } else {
            int last = block->first + block->count - 1;
            RIBBON_LinearVOffsetJoint *joints = block->particles;

            RIBBON_SetJoint__FP25RIBBON_LinearVOffsetJointPC25RIBBON_LinearVOffsetPointfPC21RIBBON_LinearSettings(
                &joints[last], point, 1.0f, group->settings);
        }
    }
}
