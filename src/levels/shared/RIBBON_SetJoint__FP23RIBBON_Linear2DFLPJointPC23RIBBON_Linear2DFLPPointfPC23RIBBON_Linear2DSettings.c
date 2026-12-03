struct Vec3 {
    float x, y, z;
};

struct Point {
    struct Vec3 position;
    struct Vec3 tangent;
    struct Vec3 normal;
    float offset;
    float width;
};

struct Joint {
    float time;
    struct Vec3 position;
    struct Vec3 tangent;
    struct Vec3 normal;
    float offset;
    float width;
};

struct Settings {
    unsigned char reserved[0x14];
    float width;
    float width_adjustment;
};

void RIBBON_SetJoint__FP23RIBBON_Linear2DFLPJointPC23RIBBON_Linear2DFLPPointfPC23RIBBON_Linear2DSettings(struct Joint *joint, const struct Point *point, float time,
    const struct Settings *settings)
{
    struct Vec3 *position;
    const struct Vec3 *tangent;
    struct Vec3 *joint_tangent;
    const struct Vec3 *normal;
    struct Vec3 *joint_normal;

    joint->time = time;
    position = &joint->position;
    tangent = &point->tangent;
    joint_tangent = &joint->tangent;
    normal = &point->normal;
    joint_normal = &joint->normal;
    joint->position.x = point->position.x;
    position->y = point->position.y;
    position->z = point->position.z;
    joint->tangent.x = point->tangent.x;
    joint_tangent->y = tangent->y;
    joint_tangent->z = tangent->z;
    joint->normal.x = point->normal.x;
    joint_normal->y = normal->y;
    joint_normal->z = normal->z;
    joint->offset = point->offset;
    joint->width = (point->width + settings->width_adjustment) - settings->width;
}
