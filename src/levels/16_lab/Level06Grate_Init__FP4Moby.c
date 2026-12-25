/* Level06Grate_Init__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the grate's draw and update distances, takes its value at 0x70 from the
 * parameters and clears the parameter at 0x5C.
 */

typedef struct GrateParams {
    char pad_00[0x44];
    float field_44;                 /* 0x44 */
    char pad_48[0x14];
    int field_5C;                   /* 0x5C */
} GrateParams;

typedef struct Moby {
    char pad_00[0x54];
    GrateParams *params;            /* 0x54 */
    char pad_58[0x18];
    float field_70;                 /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

int Level06Grate_Init__FP4Moby(Moby *self)
{
    GrateParams *params = self->params;

    self->updateDistance = 30;
    self->drawDistance = 30;
    self->field_70 = params->field_44;
    params->field_5C = 0;
    return 1;
}
