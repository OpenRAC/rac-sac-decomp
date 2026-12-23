/* GAMEMAP_IsMapValid__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the map is loaded, enabled and usable outside a grind lock.
 */

/* The one-byte boolean result. */
typedef struct Bool {
    unsigned char value;
} Bool;

extern unsigned char D_FE_000FB7F0;
extern unsigned char D_FE_000FB7FE;
extern unsigned char D_FE_000FB7FF;

extern int GAMEMAP_InsideGrindLock__Fv(void);
extern int GAMEMAP_IsMapLoaded__Fv(void);

unsigned char GAMEMAP_IsMapValid__Fv(void)
{
    Bool valid;

    if (GAMEMAP_InsideGrindLock__Fv()) {
        return 0;
    }
    valid.value = 0;
    if (GAMEMAP_IsMapLoaded__Fv() && D_FE_000FB7F0 && D_FE_000FB7FE) {
        valid.value = !D_FE_000FB7FF;
    }
    return valid.value;
}
