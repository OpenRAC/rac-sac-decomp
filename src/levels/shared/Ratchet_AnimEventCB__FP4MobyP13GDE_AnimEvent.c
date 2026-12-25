/* Ratchet_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Animation event callback of the hero: passes footstep events on.
 */

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x24];
    unsigned int id;            /* 0x24 */
} GDE_AnimEvent;

extern void Ratchet_UpdateFootsteps__FP4MobyP13GDE_AnimEvent(Moby *moby, GDE_AnimEvent *event);

int Ratchet_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    if (event->id == 0x5F660CB5) {
        Ratchet_UpdateFootsteps__FP4MobyP13GDE_AnimEvent(self, event);
    }
    return 0;
}
