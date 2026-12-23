/* Arena1Screwlevator_TurnSkirt__FP4Mobyf -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the skirt of the screwlevator around its own axis, keeping its position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x54 - 0x3C];
    struct ScrewlevatorParams *params; /* 0x54 */
} Moby;

typedef struct ScrewlevatorParams {
    Moby *skirt;                    /* 0x00 */
} ScrewlevatorParams;

extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(void *matrix, float angle);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Arena1Screwlevator_TurnSkirt__FP4Mobyf(Moby *self, float turns)
{
    ScrewlevatorParams *params = self->params;
    VEC3 pos;

    CopyVec3(&pos, &params->skirt->pos);
    VEC_rotateMatrix4AroundY__FP7MATRIX4f(params->skirt, turns * 3.14159265f);
    CopyVec3(&params->skirt->pos, &pos);
}
