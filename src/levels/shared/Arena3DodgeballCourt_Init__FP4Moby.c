/* Arena3DodgeballCourt_Init__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Accepts the court only when both of its links lead to dodgeball cannons.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby Moby;

typedef struct CourtParams {
    Moby *cannons[2];               /* 0x00 */
} CourtParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    CourtParams *params;            /* 0x54 */
};

int Arena3DodgeballCourt_Init__FP4Moby(Moby *self)
{
    CourtParams *params = self->params;

    if (params->cannons[0] == 0 || params->cannons[0]->type->id != 0x8B8DD6A4
        || params->cannons[1] == 0 || params->cannons[1]->type->id != 0x8B8DD6A4) {
        return 0;
    }
    return 1;
}
