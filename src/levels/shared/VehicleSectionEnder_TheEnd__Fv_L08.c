/* VehicleSectionEnder_TheEnd__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports the challenge as won and puts the section ender into its last mode.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
} Moby;

extern Moby *D_L08_001F080C;    /* the section ender */
extern void VehicleSectionEnder_ChallengeWon__Fv(void);

void VehicleSectionEnder_TheEnd__Fv(void)
{
    VehicleSectionEnder_ChallengeWon__Fv();
    D_L08_001F080C->mode = 4;
}
