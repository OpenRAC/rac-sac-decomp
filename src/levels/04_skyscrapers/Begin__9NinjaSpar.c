/* Begin__9NinjaSpar -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the spar to its initial substate unless the partner health check passes.
 */

struct NinjaSpar;

extern int CheckPartnerHealth__9NinjaSpar(struct NinjaSpar *self);
extern void SwitchSubstate__9NinjaSpar17NinjaSparSubstate(struct NinjaSpar *self, int substate);

void Begin__9NinjaSpar(struct NinjaSpar *self)
{
    if (CheckPartnerHealth__9NinjaSpar(self) == 0) {
        SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self, 0);
    }
}
