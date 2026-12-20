/* BGMusicCB__11ApeLevelDefP12TiXmlElement -- 84 bytes. FE.REL 0x0025E8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x29; 2 of 21 words differ.
 * Everything matches except the order of the two argument moves before the
 * string copy call: the compiler moves the attribute result into the second
 * argument first, retail sets the destination argument first. This is an
 * argument move ordering mismatch.
 *
 * If a level definition is currently loaded, looks up the background music
 * attribute on the XML element and copies it into a string field of that
 * level definition, returning 1; otherwise returns 0.
 *
 * Reopen with a form that does not pre-advance the destination pointer into
 * a local, such as computing the destination address inline in the copy
 * call or after the attribute lookup, so the destination argument is
 * materialized at a different point.
 */
extern char *D_FE_00256790;
extern const char D_FE_00111B70[];
extern const char *Attribute__C12TiXmlElementPCc(const void *self, const char *name);
extern void Strncpy__9ApeStringPcPCci(char *self, const char *src, int n);

int BGMusicCB__11ApeLevelDefP12TiXmlElement(void *element)
{
    char *def = D_FE_00256790;
    const char *value;

    if (def == 0)
        return 0;
    def += 0x314;
    value = Attribute__C12TiXmlElementPCc(element, D_FE_00111B70);
    Strncpy__9ApeStringPcPCci(def, value, 0x80);
    return 1;
}
