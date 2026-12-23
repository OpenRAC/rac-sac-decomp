/* Lvl03DanceController_CanActivate__FP4MobyT0 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a button controller may start while the dance is running: the
 * expected one always may, otherwise it depends on the moby that asks.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct DanceControllerParams {
    Moby *first;                    /* 0x00 */
} DanceControllerParams;

typedef struct ButtonControllerParams {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} ButtonControllerParams;

extern Moby *D_L07_0025BFC0;

typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

static __inline__ Bool IsInactive(const Moby *moby)
{
    Bool result;

    result.value = (moby->flags & 1) == 0;
    return result;
}

int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *activator)
{
    DanceControllerParams *params = D_L07_0025BFC0->params;

    if (D_L07_0025BFC0->mode != 1) {
        return 0;
    }
    if (params->first != 0) {
        if (controller != params->first) {
            return 0;
        }
        ((ButtonControllerParams *)controller->params)->unk_04 = 1;
        params->first = 0;
        return 1;
    }
    if (activator != 0) {
        return IsInactive(activator).value;
    }
    return 0;
}
