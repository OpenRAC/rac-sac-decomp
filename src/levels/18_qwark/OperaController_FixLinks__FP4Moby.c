/* OperaController_FixLinks__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a run of 4-byte link slots inside the object's sub-record, calling the
 * curve-link initialiser on each until it reports failure or 14 slots are done.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16BBF8.c.
 */

typedef struct Moby {
    char pad00[0x54];
    char *sub;               /* 0x54 */
} Moby;

extern int MOBY_InitCurveLink__FP9CurveLink(void *link);

void OperaController_FixLinks__FP4Moby(Moby *self)
{
    char *p;
    unsigned int i;

    i = 0;
    p = self->sub + 0x14;
    do {
        if (!MOBY_InitCurveLink__FP9CurveLink(p)) {
            break;
        }
        i++;
        p += 4;
    } while (i < 0xE);
}
