/* Lvl07PipeLid_FixLinks__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the two mobylinks stored in this object's link data, then
 * loads the sound set for the pipe lid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Arena3FlippyFloor_FixLinks__FP4Moby.c.
 */

struct MobyLink;
struct SOUND_ASSET_HANDLE;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
                                                             unsigned int id,
                                                             const unsigned int *names,
                                                             int count);
extern char D_L19_003BF170[];
extern unsigned int D_L19_002BB7D8[];

struct Moby {
    unsigned char reserved[0x54];   /* 0x00 */
    unsigned char *link_data;       /* 0x54 */
};

void Lvl07PipeLid_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 4), 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L19_003BF170,
                                                     0x6DBE0EA3, D_L19_002BB7D8, 2);
}
