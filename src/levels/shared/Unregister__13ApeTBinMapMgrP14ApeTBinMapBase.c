/* Unregister__13ApeTBinMapMgrP14ApeTBinMapBase -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a map from the list of all maps, if it is in the list.
 */

typedef struct ApeTBinMapBase ApeTBinMapBase;

typedef struct ApeTArray {
    ApeTBinMapBase **items;                 /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ApeTArray;

extern ApeTArray *GetFLList__13ApeTBinMapMgr(void);
extern void Delete__t9ApeTArray1ZP14ApeTBinMapBasei(ApeTArray *self, int index);

static __inline__ ApeTBinMapBase **At(ApeTArray *self, int i)
{
    return &self->items[i];
}

void Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *map)
{
    ApeTArray *list = GetFLList__13ApeTBinMapMgr();
    int i;

    i = list->count;
    while (--i != -1) {
        if (*At(list, i) == map) {
            Delete__t9ApeTArray1ZP14ApeTBinMapBasei(list, i);
            return;
        }
    }
}
