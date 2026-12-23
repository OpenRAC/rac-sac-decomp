/* SetName__11ApeIDefBasePCcb -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a name into the definition (bounded, terminated) and, when asked,
 * stores its 32-bit hash.
 */

/* A name's hash as a lookup key, built on the stack. */
typedef struct NameKey {
    unsigned int hash;
    char pad_04[4];
} NameKey;

typedef struct ApeIDefBase {
    char pad_00[0x40];
    char name[0x20];            /* 0x40 */
    unsigned int hash;          /* 0x60 */
} ApeIDefBase;

extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

static __inline__ NameKey *Construct(NameKey *self, const char *text)
{
    self->hash = GenerateHash32__7ApeHashPCc(text);
    return self;
}

void SetName__11ApeIDefBasePCcb(ApeIDefBase *self, const char *name, int genHash)
{
    StrncpyTerm__9ApeStringPcPCci(self->name, name, 0x20);
    if (genHash) {
        NameKey key;

        self->hash = Construct(&key, name)->hash;
    }
}
