/* VehicleSection_Init__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the section has its trigger box and a valid collision group, links the
 * last section to the end section when challenge 2 is running, and flags the moby.
 * Returns whether the section is usable.
 */

typedef struct Moby Moby;

typedef struct VehicleSectionParams {
    void *box;           /* 0x00 */
    Moby *next;          /* 0x04 */
    char pad_08[4];
    unsigned char group; /* 0x0C */
    unsigned char unk_0D;
    unsigned char isLast; /* 0x0E */
} VehicleSectionParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    VehicleSectionParams *params; /* 0x54 */
    char pad_58[0xC];
    unsigned int flags; /* 0x64 */
};

extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern Moby *VehicleSectionEnder_GetEndSection__Fv(void);

int VehicleSection_Init__FP4Moby(Moby *moby)
{
    VehicleSectionParams *params = moby->params;

    if (params->box == 0) {
        return 0;
    }
    if (params->group < 1 || params->group > 31) {
        return 0;
    }
    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2 && params->isLast) {
        params->next = VehicleSectionEnder_GetEndSection__Fv();
    }
    moby->flags |= 0x20;
    return 1;
}
