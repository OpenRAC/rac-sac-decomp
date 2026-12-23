/* Arena_ReCalcXpForChallenge_FromSigs__FUiUi -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts one more spawn of the enemy with the given type and form signatures and adds
 * its experience to the challenge total, along with the smaller enemies it splits into.
 */

#define AMOEBOID_TYPE        0xE58DCD01
#define AMOEBOID_LARGE_FORM  0xEBDE9250
#define AMOEBOID_MEDIUM_FORM 0xDA8A5F6D
#define AMOEBOID_SMALL_FORM  0xAD8D6FFB
#define AMOEBOID_BUD_SIG     0xF1B2B8B2

#define ENEMY_KIND_COUNT 19

typedef struct ArenaEnemyXp {
    unsigned int typeSig;           /* 0x00 */
    unsigned int formSig;           /* 0x04 */
    int xp;                         /* 0x08 */
} ArenaEnemyXp;

typedef struct ArenaXpTotal {
    int xp;                         /* 0x00 */
} ArenaXpTotal;

extern const ArenaEnemyXp D_L01_002944D8[ENEMY_KIND_COUNT];
extern int D_L01_00254B30[ENEMY_KIND_COUNT];
extern ArenaXpTotal D_L01_00254B2C;

void Arena_ReCalcXpForChallenge_FromSigs__FUiUi(unsigned int typeSig, unsigned int formSig)
{
    int kind = -1;
    unsigned int i;

    for (i = 0; i < ENEMY_KIND_COUNT; i++) {
        if (D_L01_002944D8[i].typeSig == typeSig && D_L01_002944D8[i].formSig == formSig) {
            kind = i;
            break;
        }
    }
    D_L01_00254B30[kind]++;
    D_L01_00254B2C.xp += D_L01_002944D8[kind].xp;

    if (typeSig != AMOEBOID_TYPE)
        return;
    if (formSig == AMOEBOID_LARGE_FORM) {
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_TYPE, AMOEBOID_MEDIUM_FORM);
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_TYPE, AMOEBOID_MEDIUM_FORM);
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_TYPE, AMOEBOID_MEDIUM_FORM);
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_TYPE, AMOEBOID_MEDIUM_FORM);
    }
    if (formSig == AMOEBOID_MEDIUM_FORM) {
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_TYPE, AMOEBOID_SMALL_FORM);
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_TYPE, AMOEBOID_SMALL_FORM);
    }
    if (formSig == AMOEBOID_SMALL_FORM) {
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_BUD_SIG, AMOEBOID_BUD_SIG);
        Arena_ReCalcXpForChallenge_FromSigs__FUiUi(AMOEBOID_BUD_SIG, AMOEBOID_BUD_SIG);
    }
}
