/* RATCHET_ValidStateToLeaveWrench__FP7RATCHET -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the hero may put the wrench away in his current state.
 */

typedef struct RATCHET {
    char pad0[0xAB4];
    short state;
} RATCHET;

int RATCHET_ValidStateToLeaveWrench__FP7RATCHET(RATCHET *ratchet)
{
    switch (ratchet->state) {
    case 9:
    case 10:
    case 11:
    case 14:
    case 15:
    case 16:
    case 17:
    case 20:
    case 23:
    case 32:
    case 48:
        return 0;
    default:
        return 1;
    }
}
