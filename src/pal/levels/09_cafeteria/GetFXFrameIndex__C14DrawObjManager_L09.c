/* GetFXFrameIndex__C14DrawObjManager -- 16 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct DrawObjManager {
    char pad[0x43C40];
    char fxFrame;
} DrawObjManager;

int GetFXFrameIndex__C14DrawObjManager(const DrawObjManager *self)
{
    return self->fxFrame;
}
