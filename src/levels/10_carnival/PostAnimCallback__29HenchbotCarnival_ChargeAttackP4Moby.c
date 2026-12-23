/* PostAnimCallback__29HenchbotCarnival_ChargeAttackP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the animation is posed, sets off the pending firecracker effect at the
 * position of a bone and clears the request.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct ChargeData {
    char pad_00[0x1C];
    unsigned char emitPending;              /* 0x1C */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data;                       /* 0x0C */
} StateMachine;

typedef struct ChargeAttack {
    int field_00;
    StateMachine *machine;                  /* 0x04 */
} ChargeAttack;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const struct Moby *moby, VEC3 *pos, unsigned int bone, int arg3, int arg4);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

void PostAnimCallback__29HenchbotCarnival_ChargeAttackP4Moby(ChargeAttack *self, struct Moby *moby)
{
    ChargeData *data = self->machine->data;

    if (data->emitPending) {
        VEC3 pos;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 16, 1, 0);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(14, &pos);
        data->emitPending = 0;
    }
}
