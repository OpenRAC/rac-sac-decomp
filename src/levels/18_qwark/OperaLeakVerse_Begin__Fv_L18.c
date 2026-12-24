/* OperaLeakVerse_Begin__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the leak verse and with it the dam Qwark.
 */

typedef struct LeakVerseParams {
    char pad_00[4];
    struct Moby *damQwark;          /* 0x04 */
} LeakVerseParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LeakVerseParams *params;        /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *D_L18_00214264;
extern void OperaDamQwark_Begin__FP4Moby(Moby *moby);

void OperaLeakVerse_Begin__Fv(void)
{
    LeakVerseParams *params = D_L18_00214264->params;

    D_L18_00214264->mode = 1;
    D_L18_00214264->timer = 0.0f;
    OperaDamQwark_Begin__FP4Moby(params->damQwark);
}
