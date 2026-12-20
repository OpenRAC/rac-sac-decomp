/* Begin__22LizardThug_EnterPrison -- 48 bytes. LEVEL3.REL 0x0C7E78 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 4 of 12 words differ.
 * Same store scheduling mismatch as the sibling variants: the compiler
 * hoists the second word store to the front and puts a byte store in the
 * call's delay slot, while retail leaves the second word store in the delay
 * slot after the byte stores.
 *
 * Clears the arena data fields (a word, two byte flags, and a second word)
 * reached through the machine pointer and then calls the shared arena enter
 * routine.
 *
 * Reopen with a form in which the second word is stored through a
 * separately derived pointer or after the call setup, since the sibling
 * bodies are byte-identical and one source form must satisfy all of them.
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

void Begin__22LizardThug_EnterPrison(struct PrisonState *self)
{
    struct PrisonData *data = self->machine->data;

    data->field_00 = 0;
    data->flag_05 = 0;
    data->flag_04 = 0;
    data->field_08 = 0;
    Begin__10ArenaEnter(self);
}
