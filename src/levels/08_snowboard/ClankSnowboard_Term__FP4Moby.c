/* ClankSnowboard_Term__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the base vehicle of the snowboard clank, then destroys the
 * particle group held in its state block.
 */

struct Moby;
struct PAR_Group;

extern void ClankVehicle_Term__FP4Moby(struct Moby *self);
extern void PAR_DestroyGroup__FP9PAR_Group(struct PAR_Group *group);

typedef struct Moby {
    char pad_00[0x58];
    char *state;            /* 0x58 */
} Moby;

void ClankSnowboard_Term__FP4Moby(Moby *self)
{
    char *state = self->state;

    ClankVehicle_Term__FP4Moby((struct Moby *)self);
    PAR_DestroyGroup__FP9PAR_Group((struct PAR_Group *)(state + 0x180));
}
