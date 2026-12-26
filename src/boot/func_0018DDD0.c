/* func_0018DDD0 -- 464 bytes.
 *
 * Selects a locale for one category, or returns the current one when no name is
 * given. The character category accepts the C locale and the three Japanese
 * encodings and sets the largest length of a character; the other categories
 * accept the C locale only. An empty name is accepted for all of them. Returns
 * null when the locale is not supported, the previous name when the character
 * category was set, the current one when it was only asked for, and "C" for the
 * other categories. The retail code also compares the name with "C" twice for the
 * character category.
 *
 * Reconstruction of _setlocale_r of newlib, libc/locale/locale.c, adapted to the
 * game; this is not an unchanged vendor file.
 */

#define LC_ALL 0
#define LC_CTYPE 2

typedef struct Reent {
    char pad_00[0x30];
    int category;               /* 0x30 */
    const char *locale;         /* 0x34 */
} Reent;

extern int D_001D00E0;          /* largest length of a character */
extern char D_001D00E8[];       /* current name of the character category */
extern char D_001D00F0[];       /* its previous name */
extern const char D_002052E0[]; /* "" */
extern const char D_002052F0[]; /* "C" */
extern const char D_002052F8[]; /* "C-JIS" */
extern const char D_00205300[]; /* "C-EUCJP" */
extern const char D_00205308[]; /* "C-SJIS" */

extern int func_00184C34(const char *a, const char *b);
extern char *func_00184D80(char *to, const char *from);
extern unsigned int func_00184E98(const char *text);

const char *func_0018DDD0(Reent *reent, int category, const char *locale)
{
    if (locale) {
        if (category != LC_CTYPE) {
            if (func_00184C34(locale, D_002052F0) && func_00184C34(locale, D_002052E0)) return 0;
            if (category == LC_ALL) {
                func_00184D80(D_001D00F0, D_001D00E8);
                func_00184D80(D_001D00E8, locale);
                D_001D00E0 = 1;
            }
        } else {
            if (func_00184C34(locale, D_002052F0) && func_00184C34(locale, D_002052E0) &&
                func_00184C34(locale, D_002052F0) && func_00184C34(locale, D_002052F8) &&
                func_00184C34(locale, D_00205300) && func_00184C34(locale, D_00205308)) return 0;
            func_00184D80(D_001D00F0, D_001D00E8);
            func_00184D80(D_001D00E8, locale);
            if (!func_00184C34(locale, D_002052F8)) D_001D00E0 = 8;
            else if (func_00184E98(locale) > 1) D_001D00E0 = 2;
            else D_001D00E0 = 1;
        }
        reent->locale = locale;
        reent->category = category;
        if (category == LC_CTYPE) return D_001D00F0;
    } else {
        if (category == LC_CTYPE) return D_001D00E8;
    }
    return D_002052F0;
}
