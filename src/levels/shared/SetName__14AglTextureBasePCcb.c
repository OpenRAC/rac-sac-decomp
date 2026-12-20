/* SetName__14AglTextureBasePCcb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a name into the texture's 32-byte name field, terminates it, and
 * when the flag is set stores a 32-bit hash of the name.
 */

typedef struct AglTextureBase AglTextureBase;

struct AglTextureBase
{
    char pad_00[0x10];
    char name[0x20];          /* 0x10 */
    unsigned int hash;        /* 0x30 */
};

extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

void SetName__14AglTextureBasePCcb(AglTextureBase *self, const char *name, int flag)
{
    Strncpy__9ApeStringPcPCci(self->name, name, 0x20);
    self->name[0x1F] = 0;
    if (flag) {
        self->hash = GenerateHash32__7ApeHashPCc(self->name);
    }
}
