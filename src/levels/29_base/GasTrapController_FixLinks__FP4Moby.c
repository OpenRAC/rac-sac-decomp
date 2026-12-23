/* GasTrapController_FixLinks__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a gas trap controller: its volumes, its gas traps and
 * the two shrubs. The number of volumes found is kept as the mode.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct ShrubLink {
    void *shrub;
} ShrubLink;

typedef struct GasTrapControllerParams {
    MobyLink volumes[2];  /* 0x00 */
    MobyLink traps[8];    /* 0x08 */
    ShrubLink shrubA;     /* 0x28 */
    ShrubLink shrubB;     /* 0x2C */
} GasTrapControllerParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;               /* 0x45 */
    char pad_46[0x0E];
    GasTrapControllerParams *params;  /* 0x54 */
};

extern int GU_SetupMobyLinkArray__FP8MobyLinkUi(MobyLink *links, unsigned int count);
extern int MOBY_InitShrubLink__FP9ShrubLink(ShrubLink *link);

void GasTrapController_FixLinks__FP4Moby(Moby *self)
{
    GasTrapControllerParams *params = self->params;

    self->mode = GU_SetupMobyLinkArray__FP8MobyLinkUi(params->volumes, 2);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->traps, 8);
    MOBY_InitShrubLink__FP9ShrubLink(&params->shrubA);
    MOBY_InitShrubLink__FP9ShrubLink(&params->shrubB);
}
