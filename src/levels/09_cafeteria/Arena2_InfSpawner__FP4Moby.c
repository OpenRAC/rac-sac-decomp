/* Arena2_InfSpawner__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the round of endless swarms: flips every swarm cap that is not broken yet
 * and restarts the timer of the help message.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x80 - 0x46];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x3C - 0x10];
    unsigned int count;             /* 0x3C */
} MobyType;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void Arena2SwarmCap_FlipOnBroken__FP4Moby(Moby *self);
extern void Arena2SwarmSpawner_ResetHelpMessageTimer__Fv(void);

int Arena2_InfSpawner__FP4Moby(Moby *self)
{
    MobyType *type = MOBY_GetType__FUi(0x1B3D610E);
    unsigned int i;

    if (type != 0) {
        for (i = 0; i < type->count; i++) {
            if (type->mobys[i].mode != 3) {
                Arena2SwarmCap_FlipOnBroken__FP4Moby(&type->mobys[i]);
            }
        }
    }
    Arena2SwarmSpawner_ResetHelpMessageTimer__Fv();
    return 0;
}
