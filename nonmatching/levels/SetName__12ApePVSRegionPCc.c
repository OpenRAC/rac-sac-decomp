/* SetName__12ApePVSRegionPCc -- 72 bytes. FE.REL 0x0AFDF0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 3 of 18 words differ.
 * Retail issues the hash store after the setup of the string-copy
 * arguments, whereas the attempt stores the hash immediately after the hash
 * call. Store scheduling.
 *
 * Hashes a name, stores the hash in the region, and copies the name into
 * its fixed-size name field with a terminating string copy.
 *
 * Reopen with the hash held in a local and the store placed after the copy
 * call, or with the copy call's destination computed before the assignment,
 * since earlier statement-order variants alone were not enough; a sibling
 * name setter's source would show the original ordering.
 */
typedef struct ApePVSRegion {
    char pad_00[0x30];
    char name_30[0x20];         /* 0x30 */
    unsigned int hash_50;       /* 0x50 */
} ApePVSRegion;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void StrncpyTerm__9ApeStringPcPCci(char *dst, const char *src, int size);

void SetName__12ApePVSRegionPCc(ApePVSRegion *self, const char *name)
{
    self->hash_50 = GenerateHash32__7ApeHashPCc(name);
    StrncpyTerm__9ApeStringPcPCci(self->name_30, name, 0x20);
}
