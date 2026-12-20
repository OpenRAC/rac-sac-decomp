/* Shutdown__9ApeObjMgr -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys and frees the object manager's array.
 */

struct ApeArrayBase;

extern struct ApeArrayBase *D_FE_00251C24;
extern void Destroy__12ApeArrayBase(struct ApeArrayBase *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *p, int pool);

void Shutdown__9ApeObjMgr(void)
{
    struct ApeArrayBase *a = D_FE_00251C24;
    if (a != 0) {
        Destroy__12ApeArrayBase(a);
        _Free__6ApeMemPv10ApeMemPool(a, 0);
        D_FE_00251C24 = 0;
    }
}
