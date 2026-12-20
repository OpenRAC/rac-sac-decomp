/* SetName__6ApeObjPCcb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a terminated name of up to 0x20 characters into the object and,
 * when requested, stores the 32-bit hash of the name.
 */

typedef struct ApeObj
{
    char pad_00[0xA7];
    char name[0x21];                /* 0xA7: 0x20 characters plus terminator */
} ApeObj;

extern void StrncpyTerm__9ApeStringPcPCci(char *dst, const char *src, int n);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *s);

void SetName__6ApeObjPCcb(ApeObj *self, const char *name, int hashed)
{
    StrncpyTerm__9ApeStringPcPCci(self->name, name, 0x20);
    if (hashed)
    {
        *(unsigned int *)((char *)self + 0xC8) = GenerateHash32__7ApeHashPCc(name);
    }
}
