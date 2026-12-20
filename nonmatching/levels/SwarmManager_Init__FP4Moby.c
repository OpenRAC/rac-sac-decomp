/* SwarmManager_Init__FP4Moby -- 88 bytes. LEVEL3.REL 0x124CF0 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x40; 4 of 22 words differ.
 * The seven-slot loop matches. In the tail, the four clearing stores come
 * out in a different order: the compiled code issues first the word store
 * that retail places in the return's delay slot, then the byte store, while
 * retail starts with the byte store. The compiled code also fills the
 * return's delay slot with a different word store than retail. Mismatch
 * class: instruction scheduling of trailing stores.
 *
 * Initialises the swarm manager state hanging off the moby: seven slots get
 * a value of -1 with their object pointers and flags cleared, then four
 * trailing fields are cleared and the function returns 1.
 *
 * Reopen with the tail fields laid out as an array or a nested struct (or
 * the byte flag folded into the preceding flag array), since reordering the
 * C statements alone did not change the schedule and the retail order may
 * reflect the true layout.
 */
struct Moby;

typedef struct SwarmSlot {
    int value;
    char pad[0x10];
} SwarmSlot;

typedef struct SwarmState {
    char pad0[4];
    SwarmSlot slot[7];                  /* 0x04 */
    char *obj[7];                       /* 0x90 */
    int f_AC;                           /* 0xAC */
    int f_B0;                           /* 0xB0 */
    unsigned char flag[7];              /* 0xB4 */
    unsigned char f_BB;                 /* 0xBB */
    int f_BC;                           /* 0xBC */
} SwarmState;

int SwarmManager_Init__FP4Moby(struct Moby *moby)
{
    SwarmState *state = *(SwarmState **)((char *)moby + 0x58);
    unsigned int i = 0;

    do {
        state->slot[i].value = -1;
        state->obj[i] = 0;
        state->flag[i] = 0;
        i++;
    } while (i != 7);
    state->f_BB = 0;
    state->f_B0 = state->f_AC = state->f_BC = 0;
    return 1;
}
