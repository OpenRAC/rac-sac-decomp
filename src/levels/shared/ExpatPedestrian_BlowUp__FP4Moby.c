/* ExpatPedestrian_BlowUp__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the pedestrian up: sets off the explosion where it stands and scatters its
 * parts.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void ExpatBits_Create__FP4Moby(Moby *moby);

void ExpatPedestrian_BlowUp__FP4Moby(Moby *self)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &self->pos);
    ExpatBits_Create__FP4Moby(self);
}
