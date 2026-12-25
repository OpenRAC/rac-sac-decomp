/* DamOilSpill_Create__FP4MobyPC7MATRIX4 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an oil spill behind a vehicle, registers it with the vehicle section
 * and puts it into the collision group of the section the vehicle is in.
 * Returns whether the spill was created. The result of the position query and
 * the position it delivers are not used.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Sphere {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct OilSpillState {
    Sphere spheres[3];              /* 0x00 */
    struct Moby *creator;           /* 0x30 */
    VEC3 lastPos;                   /* 0x34 */
} OilSpillState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    OilSpillState *state;           /* 0x58 */
    char pad_5C[0x1F];
    unsigned char group;            /* 0x7B */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char form);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *group, Moby **section);

int DamOilSpill_Create__FP4MobyPC7MATRIX4(Moby *creator, const MATRIX4 *matrix)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xE25478F7, 0xE25478F7, matrix, 0);

    if (moby != 0) {
        OilSpillState *state = moby->state;
        VEC3 pos;
        int group;

        VehicleSection_RegisterDynamicMoby__FP4Moby(moby);
        state->creator = creator;
        VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&pos, &creator->pos, &group, 0);
        moby->group = group;
        return 1;
    }
    return 0;
}
