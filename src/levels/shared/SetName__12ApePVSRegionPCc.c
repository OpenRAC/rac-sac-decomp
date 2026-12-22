/* SetName__12ApePVSRegionPCc -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Names a region: keeps a hash of the name, for searches, and a shortened copy.
 */

typedef struct ApePVSRegion {
    char pad_00[0x30];
    char name[32];                  /* 0x30 */
    unsigned int nameHash;          /* 0x50 */
} ApePVSRegion;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern char *StrncpyTerm__9ApeStringPcPCci(char *out, const char *text, int size);

void SetName__12ApePVSRegionPCc(ApePVSRegion *self, const char *name)
{
    self->nameHash = GenerateHash32__7ApeHashPCc(name);
    StrncpyTerm__9ApeStringPcPCci(self->name, name, sizeof(self->name));
}
