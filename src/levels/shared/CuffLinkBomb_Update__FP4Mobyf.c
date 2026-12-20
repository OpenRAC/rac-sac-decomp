/* CuffLinkBomb_Update__FP4Mobyf -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Cuff-link bomb update: dispatches on the object's mode byte at 0x45 to the launch,
 * ground-wait, carrier-wait or carrier-head step; other modes do nothing.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_16F730.c.
 */
typedef struct {
    char pad0[0x45];
    unsigned char mode;      /* 0x45 */
} Obj;

extern void CuffLinkBomb_UpdateLaunch__FP4Moby(Obj *o);
extern void CuffLinkBomb_WaitGround__FP4Moby(Obj *o);
extern void CuffLinkBomb_GoToCarrierHead__FP4Moby(Obj *o);
extern void CuffLinkBomb_WaitCarrier__FP4Moby(Obj *o);

void CuffLinkBomb_Update__FP4Mobyf(Obj *o, float unused)
{
    switch (o->mode) {
    case 0:
        CuffLinkBomb_UpdateLaunch__FP4Moby(o);
        break;
    case 3:
        CuffLinkBomb_WaitCarrier__FP4Moby(o);
        break;
    case 1:
        CuffLinkBomb_WaitGround__FP4Moby(o);
        break;
    case 2:
        CuffLinkBomb_GoToCarrierHead__FP4Moby(o);
        break;
    }
}
