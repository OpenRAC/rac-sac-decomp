/* RATCHET_SetWeaponHandVisibility__FP7RATCHETb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows or hides the weapon hand mesh group of Ratchet's hand moby, unless
 * the first-person view is active.
 */

struct Moby;

typedef struct RATCHET {
    char pad_000[0x260];
    struct Moby *handMoby;      /* 0x260 */
} RATCHET;

extern int FIRSTPERSON_IsActive__FP6PLAYER(RATCHET *player);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(struct Moby *moby, unsigned int group, int enabled);

void RATCHET_SetWeaponHandVisibility__FP7RATCHETb(RATCHET *self, int visible)
{
    if (FIRSTPERSON_IsActive__FP6PLAYER(self)) {
        return;
    }
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self->handMoby, 9, visible);
}
