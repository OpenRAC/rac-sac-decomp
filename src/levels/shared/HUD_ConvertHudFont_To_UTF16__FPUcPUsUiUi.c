/* HUD_ConvertHudFont_To_UTF16__FPUcPUsUiUi -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a string in the game's font encoding to UTF-16, up to a number of
 * characters and the room in the output, and returns the length with the
 * terminator.
 * The original tests the page flag again when it selects the page, although it
 * has just branched on it.
 */

typedef unsigned char u8;
typedef unsigned short u16;

/* The two codes before a character that name its font page. */
static __inline__ int IsPageCode(u8 ch)
{
    return (u8)(ch - 0x92) < 2;
}

/* The font page such a code selects; anything else is on page 0. */
static __inline__ int GetPage(u8 ch, u8 isPage)
{
    return isPage ? ch - 0x92 : 0;
}

int HUD_ConvertHudFont_To_UTF16__FPUcPUsUiUi(u8 *src, u16 *dst, unsigned int room, unsigned int length)
{
    int count = 0;
    unsigned int i;

    if (src == 0 || dst == 0 || length == 0 || room == 0) {
        return 0;
    }
    i = 0;
    while (i < length && *src != 0) {
        u8 ch = *src;
        int code = 0;
        int isPage = IsPageCode(ch);

        if (isPage) {
            int page;

            page = GetPage(ch, isPage);
            if (page == 1) {
                /* Second font page. */
                src++;
                ch = *src;
                switch (ch) {
                case 0x27:
                    code = 0xFF53;
                    break;
                case 0x28:
                    code = 0xFF01;
                    break;
                case 0x29:
                    code = 0xFF1F;
                    break;
                case 0x2A:
                    code = 0x266A;
                    break;
                default:
                    code = ch | 0x3000;
                    break;
                }
            }
        } else if (ch == 0xA5) {
            code = 0xFFE5;
        }
        if (code == 0) {
            switch (ch) {
            case 0x89:
                code = 0x2026;
                break;
            case 0x8A:
                code = 0xAE;
                break;
            case 0xAA:
                code = 0xFFFD;
                break;
            case 0xB5:
                code = 0x20AC;
                break;
            default:
                code = ch;
                break;
            }
        }
        *dst = code;
        src++;
        dst++;
        i++;
        count++;
        if (--room == 0) {
            break;
        }
    }
    *dst = 0;
    return count + 1;
}
