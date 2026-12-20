/* NightWatchmanShared_TurnOffSpotlight__FP4Moby -- 76 bytes. LEVEL1.REL 0x137908 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x24; 3 of 19 words differ.
 * Retail places the word store for the timer ahead of the byte store that
 * clears the on flag, filling the branch delay slot on the null-spotlight
 * path. The compiled code reorders the two stores so the byte clear comes
 * first in both tails. This is a store scheduling mismatch in the shared
 * tail.
 *
 * When the watchman's spotlight is marked on, destroys the spotlight if one
 * exists, then clears the spotlight pointer, a timer word and the on flag.
 *
 * Reopen with the null-spotlight path written as its own branch that stores
 * the timer word and then the flag byte, with the non-null path as a
 * separate branch, so the compiler does not have one shared tail to
 * reorder.
 */
struct Spotlight;

struct NightWatchmanRec {
    char pad_00[0x2C];
    struct Spotlight *spotlight;  /* 0x2C */
    char pad_30[4];
    int f_34;                     /* 0x34 */
    char pad_38[0x78 - 0x38];
    unsigned char on;             /* 0x78 */
};

struct Moby {
    char pad_00[0x58];
    struct NightWatchmanRec *rec; /* 0x58 */
};

extern void Spotlight_Destroy__FP9Spotlight(struct Spotlight *spotlight);

void NightWatchmanShared_TurnOffSpotlight__FP4Moby(struct Moby *moby)
{
    struct NightWatchmanRec *rec = moby->rec;

    if (rec->on != 0) {
        if (rec->spotlight != 0) {
            Spotlight_Destroy__FP9Spotlight(rec->spotlight);
            rec->spotlight = 0;
        }
        rec->f_34 = 0;
        rec->on = 0;
    }
}
