/* OnLevelStartUpUnLoad__14DrawObjManager -- 20 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct DrawObjManager {
    char pad[0x2CA98];
    unsigned char flag;
} DrawObjManager;

void OnLevelStartUpUnLoad__14DrawObjManager(DrawObjManager *self)
{
    self->flag = 0;
}
