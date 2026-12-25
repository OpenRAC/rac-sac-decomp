/* ThermOpticTarget_GetTargetMaterialID__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the material that shows the alien code of the target.
 */

typedef struct TargetProps {
    unsigned char codeIndex;                /* 0x00 */
    int levelId;                            /* 0x04 */
} TargetProps;

typedef struct TargetState {
    int levelId;                            /* 0x00 */
    float halfWidth;                        /* 0x04 */
    float halfHeight;                       /* 0x08 */
    unsigned char captured;                 /* 0x0C */
    unsigned int material;                  /* 0x10 */
} TargetState;

typedef struct Moby {
    char pad_00[0x54];
    TargetProps *props;                     /* 0x54 */
    TargetState *state;                     /* 0x58 */
} Moby;

extern unsigned int D_L01_003B0DE0[];

unsigned int ThermOpticTarget_GetTargetMaterialID__FP4Moby(Moby *self)
{
    TargetState *state = self->state;

    return D_L01_003B0DE0[state->material];
}
