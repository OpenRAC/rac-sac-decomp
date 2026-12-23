/* func_L01_0095D0 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks a position against a navigation area and returns why it is not allowed:
 * 1 no floor, 2 inside an excluded trigger, 3 outside its own trigger, 4 not a valid
 * position for the area, 0 when it is fine.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate {
    char pad_00[0x10];
    void *trigger;                  /* 0x10 */
    char pad_14[4];
    void *triggers;                 /* 0x18 */
    char pad_1C[0xC];
    const void *vtable;             /* 0x28 */
    char pad_2C[5];
    unsigned char ignoreFloor;      /* 0x31 */
} Navigate;

extern const char G_navigateVTable[];

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(void *triggers, const void *pos);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *self, const VEC4 *pos, int a2, float height);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ void CopyVector(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ unsigned char ClampToFloor(VEC4 *pos, float height)
{
    return GU_ClampToFloor__FP4VEC3fPfb(pos, height, 0, 1);
}

int func_L01_0095D0(const Navigate *self, const VEC4 *pos)
{
    VEC4 floorPos;

    if (self->trigger != 0 && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(self->trigger, pos))
        return 3;
    if (self->triggers != 0 && TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(self->triggers, pos))
        return 2;
    if (self->vtable != G_navigateVTable && !Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(self, pos, 1, 0.75f))
        return 4;
    CopyVector(&floorPos, pos);
    if (!self->ignoreFloor && !ClampToFloor(&floorPos, 0.75f))
        return 1;
    return 0;
}
