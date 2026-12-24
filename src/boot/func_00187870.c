/* func_00187870 -- 828 bytes.
 *
 * A function of the boot executable at 0x00187870; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads one multibyte character of a string by the current locale: Shift JIS,
 * EUC, JIS with its escape sequences, or single bytes. Stores the wide
 * character and returns the number of bytes it took, or -1 when they are not
 * a valid character. For JIS the state keeps the active character set.
 * For Shift JIS and EUC the original reads the first byte before it tests
 * the string for null.
 *
 * Follows newlib/libc/stdlib/mbtowc_r.c of newlib. This is not an unchanged
 * vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_mbtowc_r.c.
 */

typedef int wchar_t;
typedef unsigned int size_t;

struct _reent
{
  char _pad[0x34];
  char *_current_locale;
};

typedef enum { ESCAPE, DOLLAR, BRACKET, AT, B, J,
               NUL, JIS_CHAR, OTHER, JIS_C_NUM } JIS_CHAR_TYPE;
typedef enum { ASCII, A_ESC, A_ESC_DL, JIS, JIS_1, JIS_2, J_ESC, J_ESC_BR,
               J2_ESC, J2_ESC_BR, DONE, INV, JIS_S_NUM } JIS_STATE;
typedef enum { COPY_A, COPY_J, COPY_J2, MAKE_A, MAKE_J, NOOP, EMPTY, ERROR } JIS_ACTION;

/* The next state and the action for each state and character type. */
extern JIS_STATE D_001CF8E8[JIS_S_NUM][JIS_C_NUM];
extern JIS_ACTION D_001CFA98[JIS_S_NUM][JIS_C_NUM];

#define ESC_CHAR 0x1b
#define _issjis1(c)    ((c) >= 0x81 && (c) <= 0x9f || (c) >= 0xe0 && (c) <= 0xef)
#define _issjis2(c)    ((c) >= 0x40 && (c) <= 0x7e || (c) >= 0x80 && (c) <= 0xfc)
#define _iseucjp(c)    ((c) >= 0xa1 && (c) <= 0xfe)
#define _isjis(c)      ((c) >= 0x21 && (c) <= 0x7e)

extern int func_00184C34 (const char *, const char *);
extern size_t func_00184E98 (const char *);

int
func_00187870 (struct _reent *r, wchar_t *pwc, const char *s, size_t n, int *state)
{
  wchar_t dummy;
  unsigned char *t = (unsigned char *)s;

  if (pwc == 0)
    pwc = &dummy;

  if (s != 0 && n == 0)
    return -1;

  if (r->_current_locale == 0 ||
      (func_00184E98 (r->_current_locale) <= 1))
    { /* fall-through */ }
  else if (!func_00184C34 (r->_current_locale, "C-SJIS"))
    {
      int char1 = *t;
      if (s == 0)
        return 0;  /* not state-dependent */
      if (_issjis1 (char1))
        {
          int char2 = t[1];
          if (n <= 1)
            return -1;
          if (_issjis2 (char2))
            {
              *pwc = (((wchar_t)*t) << 8) + (wchar_t)(*(t+1));
              return 2;
            }
          else
            return -1;
        }
    }
  else if (!func_00184C34 (r->_current_locale, "C-EUCJP"))
    {
      int char1 = *t;
      if (s == 0)
        return 0;  /* not state-dependent */
      if (_iseucjp (char1))
        {
          int char2 = t[1];
          if (n <= 1)
            return -1;
          if (_iseucjp (char2))
            {
              *pwc = (((wchar_t)*t) << 8) + (wchar_t)(*(t+1));
              return 2;
            }
          else
            return -1;
        }
    }
  else if (!func_00184C34 (r->_current_locale, "C-JIS"))
    {
      JIS_STATE curr_state;
      JIS_ACTION action;
      JIS_CHAR_TYPE ch;
      unsigned char *ptr;
      int i, curr_ch;

      if (s == 0)
        {
          *state = 0;
          return 1;  /* state-dependent */
        }

      curr_state = (*state == 0 ? ASCII : JIS);
      ptr = t;

      for (i = 0; i < n; ++i)
        {
          curr_ch = t[i];
          switch (curr_ch)
            {
            case ESC_CHAR:
              ch = ESCAPE;
              break;
            case '$':
              ch = DOLLAR;
              break;
            case '@':
              ch = AT;
              break;
            case '(':
              ch = BRACKET;
              break;
            case 'B':
              ch = B;
              break;
            case 'J':
              ch = J;
              break;
            case '\0':
              ch = NUL;
              break;
            default:
              if (_isjis (curr_ch))
                ch = JIS_CHAR;
              else
                ch = OTHER;
            }

          action = D_001CFA98[curr_state][ch];
          curr_state = D_001CF8E8[curr_state][ch];

          switch (action)
            {
            case NOOP:
              break;
            case EMPTY:
              *state = 0;
              *pwc = (wchar_t)0;
              return i;
            case COPY_A:
              *state = 0;
              *pwc = (wchar_t)*ptr;
              return (i + 1);
            case COPY_J:
              *state = 0;
              *pwc = (((wchar_t)*ptr) << 8) + (wchar_t)(*(ptr+1));
              return (i + 1);
            case COPY_J2:
              *state = 1;
              *pwc = (((wchar_t)*ptr) << 8) + (wchar_t)(*(ptr+1));
              return (ptr - t) + 2;
            case MAKE_A:
            case MAKE_J:
              ptr = (char *)(t + i + 1);
              break;
            case ERROR:
            default:
              return -1;
            }

        }

      return -1;  /* n < bytes needed */
    }

  /* otherwise this must be the "C" locale or unknown locale */
  if (s == 0)
    return 0;  /* not state-dependent */

  *pwc = (wchar_t)*t;

  if (*t == '\0')
    return 0;

  return 1;
}
