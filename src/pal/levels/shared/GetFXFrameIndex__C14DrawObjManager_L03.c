/* GetFXFrameIndex__C14DrawObjManager -- 20 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct DrawObjManager {
    char pad[0x38000];
    char fx[0x3C41];
} DrawObjManager;

int GetFXFrameIndex__C14DrawObjManager(const DrawObjManager *self)
{
    return self->fx[0x3C40];
}
