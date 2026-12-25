/* Register__13ApeTBinMapMgrP14ApeTBinMapBase -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a map to the list of all maps. The index that Append returns is not used.
 */

struct ApeTArray;
struct ApeTBinMapBase;

extern struct ApeTArray *GetFLList__13ApeTBinMapMgr(void);
extern int Append__t9ApeTArray1ZP14ApeTBinMapBaseRCP14ApeTBinMapBase(struct ApeTArray *self, struct ApeTBinMapBase *const *item);

void Register__13ApeTBinMapMgrP14ApeTBinMapBase(struct ApeTBinMapBase *map)
{
    Append__t9ApeTArray1ZP14ApeTBinMapBaseRCP14ApeTBinMapBase(GetFLList__13ApeTBinMapMgr(), &map);
}
