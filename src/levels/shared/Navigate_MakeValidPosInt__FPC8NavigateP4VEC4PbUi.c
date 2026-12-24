/* Navigate_MakeValidPosInt__FPC8NavigateP4VEC4PbUi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a position inside the trigger of the navigator and out of the triggers it
 * avoids, then drops it to the floor when asked. Tells whether it had to move.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate {
    VEC2 target; /* 0x00 */
    float turnOffset; /* 0x08 */
    float turnSpeed; /* 0x0C */
    struct Trigger *trigger; /* 0x10 */
    struct Curve *curve; /* 0x14 */
    struct Moby *avoid; /* 0x18 */
    float speed; /* 0x1C */
    float acceleration; /* 0x20 */
    char pad_24[0x4];
    const struct NavigateVTable *vtable; /* 0x28 */
    void *userData; /* 0x2C */
    unsigned char unk_30; /* 0x30 */
    unsigned char mode; /* 0x31 */
} Navigate;

extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const struct Trigger *trigger, VEC3 *point);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const struct Moby *triggers, VEC4 *point);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *point, float height, float *floor, int snap);

static __inline__ unsigned char NeedsFloor(unsigned int flags)
{
    return (flags & 1) == 0;
}

int Navigate_MakeValidPosInt__FPC8NavigateP4VEC4PbUi(const Navigate *self, VEC4 *pos, unsigned char *moved, unsigned int flags)
{
    if (moved != 0) {
        *moved = 0;
    }
    if (self->trigger != 0 && !(unsigned char)TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(self->trigger, (VEC3 *)pos)) {
        if (moved != 0) {
            *moved = 1;
        }
    }
    if (self->avoid != 0 && !(flags & 2) && TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(self->avoid, pos)) {
        if (moved != 0) {
            *moved = 1;
        }
    }
    if (NeedsFloor(flags)) {
        return (unsigned char)GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)pos, 0.75f, 0, 1);
    }
    return 1;
}
