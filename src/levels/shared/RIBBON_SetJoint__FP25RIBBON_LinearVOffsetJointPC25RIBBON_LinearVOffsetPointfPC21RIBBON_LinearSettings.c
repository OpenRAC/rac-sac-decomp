struct Vec3 {
    float x, y, z;
};

struct Point {
    struct Vec3 position;
    struct Vec3 tangent;
    float offset;
};

struct Joint {
    float time;
    struct Vec3 position;
    struct Vec3 tangent;
    float offset;
};

struct Settings {
    unsigned char reserved[0x14];
    float width;
    float width_adjustment;
};

void RIBBON_SetJoint__FP25RIBBON_LinearVOffsetJointPC25RIBBON_LinearVOffsetPointfPC21RIBBON_LinearSettings(struct Joint *joint, const struct Point *point, float time,
    const struct Settings *settings)
{
    struct Vec3 *position;
    const struct Vec3 *tangent;
    struct Vec3 *joint_tangent;

    joint->time = time;
    position = &joint->position;
    tangent = &point->tangent;
    joint_tangent = &joint->tangent;
    joint->position.x = point->position.x;
    position->y = point->position.y;
    position->z = point->position.z;
    joint->tangent.x = point->tangent.x;
    joint_tangent->y = tangent->y;
    joint_tangent->z = tangent->z;
    joint->offset = point->offset;
}
