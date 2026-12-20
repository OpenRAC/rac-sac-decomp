/* HUD_SprintReorderTag__FPcUiUiT0N20 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a localized HUD string with up to three arguments, reordered by
 * the index list stored in the string. Returns 1 when the string was
 * formatted and 0 when the id has no tagged string.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A8D40.c.
 */
typedef struct Args_HUD {
    char *s[3];
} Args_HUD;

extern unsigned char D_FE_0011C770;

extern unsigned char *GetStr__Fi(int id);
extern void HUD_GetLocalizedStringParamOrder__FPcP22tHUD_StringOrderParams(unsigned char *msg, int *idx);
extern int snprintf(char *buf, unsigned int size, const char *fmt, ...);

static __inline__ int is_msg_HUD(unsigned char *m)
{
    return m != 0 && m[0] == 0x91;
}

int HUD_SprintReorderTag__FPcUiUiT0N20(char *dst, unsigned int size, unsigned int id, char *s1, char *s2, char *s3)
{
    unsigned char *msg;
    int idx[3];
    Args_HUD out;
    Args_HUD in;
    unsigned char dflt;

    msg = GetStr__Fi(id);
    if ((is_msg_HUD(msg) & 0xFF) != 0) {
        HUD_GetLocalizedStringParamOrder__FPcP22tHUD_StringOrderParams(msg, idx);
        dflt = D_FE_0011C770;
        in.s[0] = (char *)&dflt;
        in.s[1] = (char *)&dflt;
        in.s[2] = (char *)&dflt;
        out = in;
        in.s[0] = s1;
        in.s[1] = s2;
        in.s[2] = s3;
        if (idx[0] != 0) {
            out.s[0] = in.s[idx[0] - 1];
        }
        if (idx[1] != 0) {
            out.s[1] = in.s[idx[1] - 1];
        }
        if (idx[2] != 0) {
            out.s[2] = in.s[idx[2] - 1];
        }
        snprintf(dst, size, (char *)msg + 2, out.s[0], out.s[1], out.s[2]);
        return 1;
    }
    return 0;
}
