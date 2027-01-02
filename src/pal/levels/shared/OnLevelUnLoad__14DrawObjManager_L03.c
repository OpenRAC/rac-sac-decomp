/* OnLevelUnLoad__14DrawObjManager -- 20 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct DrawObjManager {
    char pad[0x38000];
    char loaded[0x3C7D];
} DrawObjManager;

void OnLevelUnLoad__14DrawObjManager(DrawObjManager *self)
{
    self->loaded[0x3C7C] = 0;
}
