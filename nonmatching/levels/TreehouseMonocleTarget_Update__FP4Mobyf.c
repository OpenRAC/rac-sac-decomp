/* TreehouseMonocleTarget_Update__FP4Mobyf -- 200 bytes. LEVEL31.REL 0x0F7090 (1 placement).
 *
 * Not a match. Profile rac5-pinned-mfc1:-O2 -G0.
 * First difference: body byte 0x21; 2 of 50 words differ.
 * Everything matches except the address computation for the selected entry:
 * retail sums the entry offset into the register holding the scaled index,
 * while the compiled code sums into the register holding the list base,
 * which also changes the following tag load's base register. Mismatch
 * class: register allocation (operand order did not change it).
 *
 * When the selected entry of the target list carries the monocle tag, folds
 * the pulse phase held in the object's state block into a triangle wave,
 * writes an alpha-tinted colour into the object's colour field, and then
 * advances the phase, wrapping it at two.
 *
 * Reopen with the entry reached by ordinary array indexing on a typed entry
 * array (the multiply-by-record-size spelled by the compiler) rather than a
 * manual multiply plus byte-pointer cast.
 */
struct TreeEntry {
    char pad_00[0x20];
    unsigned int id_20;             /* 0x20 */
    char pad_24[0x34 - 0x24];
};

struct TreeList {
    char pad_00[4];
    struct TreeEntry *entries_04;   /* 0x04 */
};

struct TreeState {
    char pad_00[0xC];
    float phase_0C;                 /* 0x0C */
};

struct TreeMonocleTarget {
    char pad_00[0x40];
    struct TreeList *list_40;       /* 0x40 */
    unsigned char index_44;         /* 0x44 */
    char pad_45[0x58 - 0x45];
    struct TreeState *state_58;     /* 0x58 */
    char pad_5C[0x6C - 0x5C];
    int color_6C;                   /* 0x6C */
};

void TreehouseMonocleTarget_Update__FP4Mobyf(struct TreeMonocleTarget *self, float delta)
{
    struct TreeEntry *entry;

    entry = (struct TreeEntry *)(self->index_44 * 0x34 + (char *)self->list_40->entries_04);
    if (entry->id_20 == 0xDD406F08u) {
        struct TreeState *state = self->state_58;
        float *phase = &state->phase_0C;
        int *color = &self->color_6C;
        float adjusted;

        if (*phase < 1.0f)
            adjusted = *phase;
        else
            adjusted = 2.0f - *phase;
        *color = 0xff000000 | (int)(adjusted * 88.0f + 112.0f);
        *phase = *phase + delta;
        if (*phase >= 2.0f)
            *phase = *phase - 2.0f;
    }
}
