/* Begin__16ArenaEnterPrison -- 48 bytes. LEVEL3.REL 0x156610 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 4 of 12 words differ.
 * The compiler puts the second word store first and a byte store in the
 * call's delay slot, while retail does the word, two byte stores, and
 * leaves the second word store in the delay slot. Scheduling mismatch only.
 *
 * Clears the prison state fields in the machine's data block and then calls
 * the shared arena enter routine.
 *
 * Reopen together with the other enter-state variants sharing this body;
 * try typing the second word differently or deriving its pointer separately
 * so the scheduler delays it.
 */
struct PrisonData {
    unsigned int field_00;      /* 0x00 */
    unsigned char flag_04;      /* 0x04 */
    unsigned char flag_05;      /* 0x05 */
    char pad_06[2];
    unsigned int field_08;      /* 0x08 */
};

struct PrisonMachine {
    char pad_00[0xC];
    struct PrisonData *data;    /* 0x0C */
};

struct PrisonState {
    char pad_00[0x4];
    struct PrisonMachine *machine; /* 0x04 */
};

extern void Begin__10ArenaEnter(void *state);

void Begin__16ArenaEnterPrison(struct PrisonState *self)
{
    struct PrisonData *data = self->machine->data;

    data->field_00 = 0;
    data->flag_05 = 0;
    data->flag_04 = 0;
    data->field_08 = 0;
    Begin__10ArenaEnter(self);
}
