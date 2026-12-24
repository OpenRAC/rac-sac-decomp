/* func_0011DCF8 -- 108 bytes.
 *
 * A function of the boot executable at 0x0011DCF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the sound system of the movie player and asks it for the function that
 * opens a sound track. Refuses a null factory, and a change of factory while
 * D_001B2D28 is set. A failed factory call keeps the previous open function.
 * Returns 1 when an open function is known. The retail code reads the factory
 * again and compares it even when it was stored just before.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkSetSoundSystem.c.
 */

typedef struct Bink Bink;
typedef struct BinkSound BinkSound;
typedef int (*BinkOpenSound)(BinkSound *, unsigned int, unsigned int, unsigned int,
                             unsigned int, Bink *);
typedef BinkOpenSound (*BinkSoundSystem)(int);

extern BinkSoundSystem D_001B2D20;
extern BinkOpenSound D_001B2D24;
extern int D_001B2D28;

int func_0011DCF8(BinkSoundSystem factory, int driver)
{
    BinkOpenSound open;

    if (factory == 0) {
        return 0;
    }
    if (D_001B2D20 == 0) {
        D_001B2D20 = factory;
    }
    if (D_001B2D20 != factory) {
        if (D_001B2D28 != 0) {
            return 0;
        }
        D_001B2D20 = factory;
    }
    open = D_001B2D20(driver);
    if (open != 0) {
        D_001B2D24 = open;
    }
    return D_001B2D24 != 0;
}
