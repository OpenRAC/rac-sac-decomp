/* UberDoor_SnapOpen__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the shared door-state helper for the moby with argument 3, then
 * clears the byte at offset 0x35 of the door state record.
 */

typedef struct UberDoorState {
    char pad_00[0x35];
    unsigned char closed;   /* 0x35 */
} UberDoorState;

typedef struct Moby {
    char pad_00[0x58];
    UberDoorState *state;   /* 0x58 */
} Moby;

extern void func_L01_112BF8(Moby *moby, int mode);

void UberDoor_SnapOpen__FP4Moby(Moby *moby)
{
    UberDoorState *state = moby->state;

    func_L01_112BF8(moby, 3);
    state->closed = 0;
}
