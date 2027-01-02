/* OnLevelUnLoad__14DrawObjManager -- 16 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct DrawObjManager {
    char pad[0x22B18];
    unsigned char loaded;
} DrawObjManager;

void OnLevelUnLoad__14DrawObjManager(DrawObjManager *self)
{
    self->loaded = 0;
}
