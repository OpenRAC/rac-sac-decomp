/* func_FE_034248 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a character code is one that is accepted: 0x2122, or one of a few single
 * byte codes of the rows 7, 10 and 11.
 */

int func_FE_034248(unsigned short character)
{
    unsigned int code = character;
    int ok = 1;

    if (code != 0x2122) {
        if (code >= 0x100) {
            ok = 0;
        } else {
            unsigned int low = code & 0xF;

            code >>= 4;
            switch (code) {
            case 7:
                if (low == 0xF)
                    ok = 0;
                break;
            case 10:
                switch (low) {
                case 0:
                case 6:
                case 8:
                case 10:
                case 11:
                case 12:
                case 15:
                    ok = 0;
                    break;
                }
                break;
            case 11:
                if (low != 2 && low != 0xF)
                    ok = 0;
                break;
            }
        }
    }
    return ok;
}
