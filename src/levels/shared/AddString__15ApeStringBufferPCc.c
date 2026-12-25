/* AddString__15ApeStringBufferPCc -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a string to the buffer for a caller that does not need its offset.
 * The offset the other overload reports is not read.
 */

struct ApeStringBuffer;

extern char *AddString__15ApeStringBufferPCcRi(struct ApeStringBuffer *self, const char *str, int *offset);

char *AddString__15ApeStringBufferPCc(struct ApeStringBuffer *self, const char *str)
{
    int offset;

    return AddString__15ApeStringBufferPCcRi(self, str, &offset);
}
