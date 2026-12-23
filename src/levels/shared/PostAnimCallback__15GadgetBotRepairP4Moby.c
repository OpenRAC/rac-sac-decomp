/* PostAnimCallback__15GadgetBotRepairP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the world position of the repair bone in the owner's data once
 * the animation has been applied.
 */

typedef struct Moby Moby;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[0x18];
    VEC3 repairPos;                /* 0x18 */
} RepairData;

typedef struct {
    char pad_00[0xC];
    RepairData *data;              /* 0x0C */
} StateMachine;

typedef struct {
    char pad_00[0x4];
    StateMachine *machine;         /* 0x04 */
} GadgetBotRepair;

extern unsigned int D_L04_002CCC10;
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a3, int a4);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void PostAnimCallback__15GadgetBotRepairP4Moby(GadgetBotRepair *self, Moby *moby)
{
    RepairData *data = self->machine->data;
    VEC3 pos;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, D_L04_002CCC10, 1, 0);
    CopyVec3(&data->repairPos, &pos);
}
