/* Push__9ApeAssertPCc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a message onto the assertion context stack while it has room and
 * counts the entry, stored or not.
 */

typedef struct AssertStack {
    int count;                              /* 0x000 */
    char entries[8][0x80];                  /* 0x004 */
} AssertStack;

extern AssertStack D_FE_00229210;

extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);

static __inline__ void PushEntry(AssertStack *self, const char *message)
{
    if (self->count < 8)
        StrncpyTerm__9ApeStringPcPCci(self->entries[self->count], message, sizeof(self->entries[0]));
    self->count++;
}

void Push__9ApeAssertPCc(const char *message)
{
    PushEntry(&D_FE_00229210, message);
}
