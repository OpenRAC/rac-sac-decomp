/* LOADER_LoadNurbs__FPcT0 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a NURBS geometry file named by a file name and a directory into a
 * freshly allocated block; returns null when any step fails.
 */

extern const char D_L01_002BB230[]; /* "%s\\%s" */

extern int sprintf(char *out, const char *format, ...);
extern unsigned int NURBS_GetGdeFileSize__FPCc(const char *path);
extern int NURBS_LoadGdeFile__FP10ApeGeomDefiPCc(void *geom, int size, const char *path);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

void *LOADER_LoadNurbs__FPcT0(char *name, char *directory)
{
    char path[512];
    int size;
    void *geom;

    sprintf(path, D_L01_002BB230, directory, name);
    size = NURBS_GetGdeFileSize__FPCc(path);
    if (size != 0) {
        geom = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
        if (geom != 0) {
            if (NURBS_LoadGdeFile__FP10ApeGeomDefiPCc(geom, size, path)) {
                return geom;
            }
            _Free__6ApeMemPv10ApeMemPool(geom, 0);
        }
    }
    return 0;
}
