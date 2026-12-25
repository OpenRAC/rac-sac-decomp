/* TimedButtonController_SetCurrentInputToNextValid__FPC32TimedButtonControllerSectionInfo -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the current input forward to the next one that has to be pressed.
 */

struct TimedButtonControllerSectionInfo;

typedef struct SectionInput {
    unsigned char button : 4;
    unsigned char kind : 4;
} SectionInput;

extern int D_L02_00348E60;
extern int D_L02_00349428;
extern SectionInput *D_L02_00349424;

/* A truth value one byte wide. */
typedef struct Truth {
    unsigned char value; /* 0x00 */
} Truth;

static __inline__ int Differs(const int *a, const int *b)
{
    return *a != *b;
}

/* Inputs of kind 0 and of kind 3 are never judged against the pressed buttons. */
static __inline__ Truth IsValidInput(int kind)
{
    int kindThree = 3;
    int kindZero = 0;
    Truth valid;

    valid.value = Differs(&kind, &kindThree) && Differs(&kind, &kindZero);
    return valid;
}

/* Steps to the next input and returns its index. */
static __inline__ int NextInput(void)
{
    return ++D_L02_00348E60;
}

void TimedButtonController_SetCurrentInputToNextValid__FPC32TimedButtonControllerSectionInfo(const struct TimedButtonControllerSectionInfo *section)
{
    while (NextInput() != D_L02_00349428) {
        if (IsValidInput(D_L02_00349424[D_L02_00348E60].kind).value) {
            return;
        }
    }
}
