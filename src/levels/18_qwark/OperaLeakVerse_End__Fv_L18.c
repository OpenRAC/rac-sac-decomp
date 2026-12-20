/* OperaLeakVerse_End__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the leak-verse state byte to 3 and destroys the moby held by its
 * link block.
 */

struct Moby;
struct LeakVerse;
struct LeakVerseLink;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

struct LeakVerseLink {
    char pad_00[4];
    struct Moby *f_04;              /* 0x04 */
};

struct LeakVerse {
    char pad_00[0x45];
    unsigned char f_45;             /* 0x45 state */
    char pad_46[0xE];
    struct LeakVerseLink *f_54;     /* 0x54 */
};

extern struct LeakVerse *D_L18_00214264;

void OperaLeakVerse_End__Fv(void)
{
    struct LeakVerse *verse = D_L18_00214264;

    verse->f_45 = 3;
    MOBY_DestroyMoby__FP4MobybN21(verse->f_54->f_04, 1, 1, 1);
}
