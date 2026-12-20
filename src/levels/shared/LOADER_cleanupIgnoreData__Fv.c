/* LOADER_cleanupIgnoreData__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys and frees the shrub and tie ignore-data arrays, clearing each
 * pointer after its array is released.
 */

struct ApeArrayBase;

extern struct ApeArrayBase *s_pIgnoreShrubData;
extern struct ApeArrayBase *s_pIgnoreTieData;
extern void Destroy__12ApeArrayBase(struct ApeArrayBase *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *p, int pool);

void LOADER_cleanupIgnoreData__Fv(void)
{
    struct ApeArrayBase *a;

    a = s_pIgnoreShrubData;
    if (a != 0) {
        Destroy__12ApeArrayBase(a);
        _Free__6ApeMemPv10ApeMemPool(a, 0);
        s_pIgnoreShrubData = 0;
    }
    a = s_pIgnoreTieData;
    if (a != 0) {
        Destroy__12ApeArrayBase(a);
        _Free__6ApeMemPv10ApeMemPool(a, 0);
        s_pIgnoreTieData = 0;
    }
}
