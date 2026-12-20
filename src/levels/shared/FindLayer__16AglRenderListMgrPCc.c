/* FindLayer__16AglRenderListMgrPCc -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the render list table for a layer whose name matches the given
 * name, compared case-insensitively. Returns the first matching layer or 0.
 */

extern int _16AglRenderListMgr$s_renderLists[];
extern int Strcasecmp__9ApeStringPCcT1(const char *a, const char *b);

void *FindLayer__16AglRenderListMgrPCc(const char *name)
{
    unsigned int i = 0;
    int *list = _16AglRenderListMgr$s_renderLists;
    int *entry;

    if (list[0] != 0) {
        entry = list + 1;
        do {
            if (Strcasecmp__9ApeStringPCcT1(*(const char **)(*entry + 0xC), name) == 0) {
                return (void *)*entry;
            }
            i++;
            entry++;
        } while (i < (unsigned int)list[0]);
    }

    return 0;
}
