/* func_00152AF8 -- 212 bytes.
 *
 * A function of the boot executable at 0x00152AF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears the buffer of the voice and calls its function at 0x98, then moves
 * the voice to a position, keeps the position reached in the object and
 * reports it to the callback of the object. Returns 20 when the voice cannot
 * be moved, otherwise the result of the move.
 */

typedef struct Voice {
    char pad_00[0x1C];
    int field_1C;
    char pad_20[0x98 - 0x20];
    int (*field_98)(void *state);
    char pad_9C[0xD8 - 0x9C];
    void *buffer;                /* 0xD8 */
    char pad_DC[0xE4 - 0xDC];
    int bufferSize;              /* 0xE4 */
    int bufferUsed;              /* 0xE8 */
    char pad_EC[0xFC - 0xEC];
    int field_FC;
} Voice;

typedef struct Object {
    char pad_00[0x20];
    unsigned int position;       /* 0x20 */
    char pad_24[0x3C - 0x24];
    Voice *voice;                /* 0x3C */
    char pad_40[0x94 - 0x40];
    int field_94;
    char pad_98[0x128 - 0x98];
    int (*callback)(struct Object *self, int index, unsigned int position, int unit);   /* 0x128 */
} Object;

extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_00163250(Voice *voice, int index, unsigned int position, int unit);
extern int func_00163DB8(Voice *voice, unsigned int *position, unsigned int unit);

int func_00152AF8(Object *self, unsigned int position)
{
    int index;
    int result;
    unsigned int reached;

    if (self->voice) {
        Voice *voice = self->voice;

        voice->bufferUsed = 0;
        if (voice->buffer) func_001848AC(voice->buffer, 0, voice->bufferSize);
        if (voice->field_98) voice->field_98(&voice->field_1C);
    }
    index = self->field_94;
    if (!self->voice->field_FC) return 20;
    result = func_00163250(self->voice, index, position, 2);
    reached = position;
    func_00163DB8(self->voice, &reached, 2);
    self->position = reached;
    if (self->callback) self->callback(self, index, reached, 2);
    return result;
}
