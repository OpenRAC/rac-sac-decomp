/* VID_GetMovieName__FUiUi -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the path of a movie from the level it belongs to and its number in the
 * movie set of that level, and remembers which movie was asked for.
 */

typedef struct GlobalVars {
    char pad_00[0x18];
    int field_18;                           /* 0x18 */
} GlobalVars;

extern GlobalVars *pGV;
typedef struct MovieSelection {
    int value;
} MovieSelection;

extern MovieSelection D_FE_000F0134;      /* the number of the movie */
extern MovieSelection D_FE_000F0138;      /* its movie set */
extern const char *D_FE_000F0140[][15];
extern const char D_FE_00114978[];        /* "FrontEnd" */
extern const char D_FE_00114988[];        /* "Level01" */
extern const char D_FE_00114990[];        /* "Level02" */
extern const char D_FE_00114998[];        /* "Level03" */
extern const char D_FE_001149A0[];        /* "Level04" */
extern const char D_FE_001149A8[];        /* "Level05" */
extern const char D_FE_001149B0[];        /* "Level06" */
extern const char D_FE_001149B8[];        /* "Level07" */
extern const char D_FE_001149C0[];        /* "Level08" */
extern const char D_FE_001149C8[];        /* "Level09" */
extern const char D_FE_001149D0[];        /* "Level10" */
extern const char D_FE_001149D8[];        /* "Credits" */
extern const char D_FE_001149E0[];        /* "Tree" */
extern const char D_FE_001149E8[];        /* "Level12" */
extern const char D_FE_001149F0[];        /* "Movies/%s/%s%s.bik" */
extern const char D_FE_00114A08[];
extern const char D_FE_00112BB0[];        /* "" */
extern const char *Make__9ApeStringPCce(const char *format, ...);

const char *VID_GetMovieName__FUiUi(unsigned int level, unsigned int movie)
{
    const char *directory;
    const char *name;
    int set;

    switch (level) {
    case 0:
        set = 0;
        directory = D_FE_00114978;
        break;
    case 1:
    case 2:
    case 3:
        set = 1;
        directory = D_FE_00114988;
        break;
    case 4:
    case 5:
    case 6:
        set = 2;
        directory = D_FE_00114990;
        break;
    case 7:
    case 8:
    case 9:
        set = 3;
        directory = D_FE_00114998;
        break;
    case 10:
    case 11:
    case 12:
        set = 4;
        directory = D_FE_001149A0;
        break;
    case 13:
    case 14:
    case 15:
        set = 5;
        directory = D_FE_001149A8;
        break;
    case 16:
    case 17:
    case 18:
        set = 6;
        directory = D_FE_001149B0;
        break;
    case 19:
    case 20:
    case 21:
        set = 7;
        directory = D_FE_001149B8;
        break;
    case 22:
    case 23:
    case 24:
        set = 8;
        directory = D_FE_001149C0;
        break;
    case 25:
    case 26:
    case 27:
        set = 9;
        directory = D_FE_001149C8;
        break;
    case 28:
    case 29:
    case 30:
        set = 10;
        directory = D_FE_001149D0;
        break;
    case 32:
        set = 11;
        directory = D_FE_001149D8;
        break;
    case 31:
        set = 13;
        directory = D_FE_001149E0;
        break;
    case 36:
        set = 12;
        directory = D_FE_001149E8;
        break;
    default:
        set = -1;
        directory = D_FE_00112BB0;
        break;
    }
    D_FE_000F0134.value = movie;
    D_FE_000F0138.value = set;
    name = D_FE_000F0140[set][movie];
    return Make__9ApeStringPCce(D_FE_001149F0, directory, name,
                                pGV->field_18 ? D_FE_00114A08 : D_FE_00112BB0);
}
