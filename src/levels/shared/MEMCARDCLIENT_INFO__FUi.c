/* MEMCARDCLIENT_INFO__FUi -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern struct {
    char pad[0xC0];
    int flags;
} *g_memcardClient_FE_108AC8;

int MEMCARDCLIENT_INFO__FUi(unsigned int mask)
{
    return (g_memcardClient_FE_108AC8->flags & mask) != 0;
}
