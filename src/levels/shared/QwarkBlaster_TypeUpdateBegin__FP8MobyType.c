/* QwarkBlaster_TypeUpdateBegin__FP8MobyType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the pre-draw callback of every blaster that is in use.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
    char pad_40[0xC];
    unsigned short numActive;               /* 0x4C */
} MobyType;

extern void QwarkBlaster_PreDrawCallback__FP4Moby(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), int stage);

void QwarkBlaster_TypeUpdateBegin__FP8MobyType(MobyType *self)
{
    if (self->numActive != 0) {
        Moby *moby;

        for (moby = self->mobys; moby != self->mobys + self->numMobys; moby++) {
            if (moby->flags & 1) {
                MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(moby, QwarkBlaster_PreDrawCallback__FP4Moby, 1);
            }
        }
    }
}
