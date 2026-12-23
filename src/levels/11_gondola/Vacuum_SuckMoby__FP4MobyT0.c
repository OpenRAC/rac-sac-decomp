/* Vacuum_SuckMoby__FP4MobyT0 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a vacuum suck in a moby with its suck cannon, and restarts its timer when the
 * moby was taken.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct VacuumState {
    int unk_00;
    struct SuckCannonManager *cannon;       /* 0x04 */
    char pad_08[0xC];
    float timer;                            /* 0x14 */
} VacuumState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    VacuumState *state;                     /* 0x58 */
} Moby;

extern int SuckCannonManager_SuckMoby__FP4MobyT0b(struct SuckCannonManager *cannon, Moby *target, int force);

void Vacuum_SuckMoby__FP4MobyT0(Moby *moby, Moby *target)
{
    if (moby->type->id == 0x22F1B404) {
        VacuumState *state = moby->state;

        if (SuckCannonManager_SuckMoby__FP4MobyT0b(state->cannon, target, 0)) {
            state->timer = 5.0f;
        }
    }
}
