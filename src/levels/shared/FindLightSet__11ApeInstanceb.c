/* FindLightSet__11ApeInstanceb -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the light set for the instance and, when it changed, stores it
 * and invalidates the instance's lights.
 */

typedef struct AVec3 {
    float x;
    float y;
    float z;
} AVec3;

typedef struct ApeInstance {
    char pad_00[0x80];
    AVec3 pos_80;                      /* 0x80 */
    char pad_8C[0xA0 - 0x8C];
    unsigned long long flags_A0;       /* 0xA0 */
    char pad_A8[0x110 - 0xA8];
    void *field_110;                   /* 0x110 */
    char pad_114[0x13C - 0x114];
    void *lightSet_13C;                /* 0x13C */
} ApeInstance;

extern void *Find__14ApeLightSetMgrUi(unsigned int value);
extern void *Find__14ApeLightSetMgrRC5AVec3(const AVec3 *pos);
extern void InvalidateLights__11ApeInstance(ApeInstance *self);

void FindLightSet__11ApeInstanceb(ApeInstance *self, int b)
{
    void *found;

    if (self->field_110 == 0) {
        return;
    }
    if (self->flags_A0 & (1ULL << 50)) {
        if (b == 0) {
            return;
        }
        self->lightSet_13C = Find__14ApeLightSetMgrUi((unsigned int)self->lightSet_13C);
        return;
    }
    found = Find__14ApeLightSetMgrRC5AVec3(&self->pos_80);
    if (self->lightSet_13C != found) {
        self->lightSet_13C = found;
        InvalidateLights__11ApeInstance(self);
    }
}
