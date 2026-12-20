/* Begin__14ArenaEnterYard -- 48 bytes. LEVEL3.REL 0x157308 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 4 of 12 words differ.
 * The written store order matches retail, but the compiler hoists the
 * second word store ahead of the others and places a byte store in the
 * call's delay slot, whereas retail leaves the second word store as the
 * delay slot instruction. This is an instruction scheduling mismatch.
 *
 * Clears the yard state fields in the machine's data block (a word, two
 * byte flags, and a second word) and then calls the shared arena enter
 * routine.
 *
 * Reopen with a form where the second word is cleared through a differently
 * typed or separately derived pointer, or with the stores split across the
 * call arguments, since several orderings already failed.
 */
typedef struct ArenaYardMachine {
    char pad_00[0xC];
    struct ArenaYardData *data; /* 0x0C */
} ArenaYardMachine;

typedef struct ArenaYardData {
    unsigned int field_00;      /* 0x00 */
    unsigned char flag_04;      /* 0x04 */
    unsigned char flag_05;      /* 0x05 */
    char pad_06[0x2];
    unsigned int field_08;      /* 0x08 */
} ArenaYardData;

typedef struct ArenaYardState {
    char pad_00[0x4];
    ArenaYardMachine *machine;  /* 0x04 */
} ArenaYardState;

extern void Begin__10ArenaEnter(ArenaYardState *self);

void Begin__14ArenaEnterYard(ArenaYardState *self)
{
    ArenaYardData *data = self->machine->data;

    data->field_00 = 0;
    data->flag_05 = 0;
    data->flag_04 = 0;
    data->field_08 = 0;
    Begin__10ArenaEnter(self);
}
