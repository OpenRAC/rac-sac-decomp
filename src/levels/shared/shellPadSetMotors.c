/* shellPadSetMotors -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends new motor values to the controller: the small motor is on or off,
 * the large one takes a strength.  Pads without actuators are skipped.
 */

typedef struct ShellPad {
    char pad_000[0x118];
    int port;                       /* 0x118 */
    int slot;                       /* 0x11C */
    char pad_120[0x12C - 0x120];
    int unk_12C;                    /* 0x12C */
    char pad_130[0x178 - 0x130];
    unsigned char motors[6];        /* 0x178 */
} ShellPad;

extern int scePadSetActDirect(int port, int slot, unsigned char *data);

void shellPadSetMotors(ShellPad *self, int small, int large)
{
    if (self->unk_12C >= 2) {
        self->motors[0] = small > 0;
        self->motors[1] = large;
        scePadSetActDirect(self->port, self->slot, self->motors);
    }
}
