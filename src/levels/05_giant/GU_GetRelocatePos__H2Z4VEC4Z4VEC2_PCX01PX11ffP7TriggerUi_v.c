/* GU_GetRelocatePos__H2Z4VEC4Z4VEC2_PCX01PX11ffP7TriggerUi_v -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random spot in a ring around a point, trying the opposite side as well,
 * until one lies inside the trigger or the tries run out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct Trigger {
    char pad_00[0x38];
    float height;                   /* 0x38 */
} Trigger;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const Trigger *trigger, VEC3 *point);

/* Random number from 0 to 1. */
static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void GU_GetRelocatePos__H2Z4VEC4Z4VEC2_PCX01PX11ffP7TriggerUi_v(const VEC4 *center, VEC2 *out,
    float minRadius, float maxRadius, const Trigger *trigger, unsigned int tries)
{
    VEC4 pos;
    VEC2 delta;
    unsigned int i;

    pos.y = trigger->height;
    pos.w = 1.0f;
    pos.x = center->x;
    pos.z = center->z;
    for (i = 0; i < tries; i++) {
        float angle = Random() * 2.0f * 3.14159265f;
        float range = maxRadius - minRadius;
        float radius;

        pos.x = cosf(angle);
        pos.z = sinf(angle);
        radius = minRadius + range * Random();
        pos.x = center->x + pos.x * radius;
        pos.z = center->z + pos.z * radius;
        delta.x = pos.x - center->x;
        delta.y = pos.z - center->z;
        if ((unsigned char)TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(trigger, (VEC3 *)&pos))
            break;
        delta.x = -delta.x;
        delta.y = -delta.y;
        pos.x = center->x + delta.x;
        pos.z = center->z + delta.y;
        if ((unsigned char)TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(trigger, (VEC3 *)&pos))
            break;
    }
    out->x = pos.x;
    out->y = pos.z;
}
