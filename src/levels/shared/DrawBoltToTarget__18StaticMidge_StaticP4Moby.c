/* DrawBoltToTarget__18StaticMidge_StaticP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shocks a target with a bolt from the ball of static, in the first free bolt
 * slot or else in place of a bolt that is fading.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct Moby Moby;

typedef struct ShockBolt {
    char pad_00[0x68];
    int phase;                  /* 0x68 */
} ShockBolt;

typedef struct StaticMidge_Static {
    char pad_00[0x1C];
    VEC3 ballPos;               /* 0x1C */
    unsigned int bolts[3];      /* 0x28 */
} StaticMidge_Static;

extern ShockBolt *ShockBoltData_GetPointer__FUi(unsigned int handle);
extern void ShockBoltData_Free__FUi(unsigned int handle);
extern unsigned int ShockMoby__18StaticMidge_StaticP4VEC3P4Moby(StaticMidge_Static *self, VEC3 *from, Moby *target);

void DrawBoltToTarget__18StaticMidge_StaticP4Moby(StaticMidge_Static *self, Moby *target)
{
    int fading = -1;
    int slot = -1;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        ShockBolt *bolt = ShockBoltData_GetPointer__FUi(self->bolts[i]);

        if (bolt == 0) {
            slot = i;
            break;
        }
        if (bolt->phase == 2)
            fading = i;
    }
    if (slot < 0 && fading >= 0) {
        ShockBoltData_Free__FUi(self->bolts[fading]);
        slot = fading;
    }
    if (slot >= 0)
        self->bolts[slot] = ShockMoby__18StaticMidge_StaticP4VEC3P4Moby(self, &self->ballPos, target);
}
