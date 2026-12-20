/* LoadAnimationLibrary__19ApeAnimationLibraryPCc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the default animation library by hashed name and, if it exists,
 * loads the named animation into it. Returns 1 on success, 0 when the
 * library is not present.
 */

extern char D_FE_0012E288[];
extern unsigned int GenerateHash32__7ApeHashPCc(char *str);
extern void *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern void LoadAnimation__19ApeAnimationLibraryPcUi(void *lib, char *name, unsigned int flags);

int LoadAnimationLibrary__19ApeAnimationLibraryPCc(char *name)
{
    void *lib = GetAnimationLibrary__19ApeAnimationLibraryUi(GenerateHash32__7ApeHashPCc(D_FE_0012E288));

    if (lib == 0) {
        return 0;
    }
    LoadAnimation__19ApeAnimationLibraryPcUi(lib, name, 0);
    return 1;
}
