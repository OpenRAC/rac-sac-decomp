/* MakeFileName__7ApeFilePCc -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the full name of a file: cuts what stands before a colon and puts the
 * root directory in front, unless the name already holds it.
 */

extern char L_229008[];
extern char L_256869[];
extern const char L_130260[];
extern char *Strchr__9ApeStringPCci(const char *s, int c);
extern char *Strcpy__9ApeStringPcPCc(char *d, const char *s);
extern char *Strstr__9ApeStringPCcT1(const char *s, const char *what);
extern char *Make__9ApeStringPCce(const char *format, ...);

const char *MakeFileName__7ApeFilePCc(const char *name)
{
    const char *colon = Strchr__9ApeStringPCci(name, ':');

    if (colon != 0) {
        char *copy = L_229008;

        Strcpy__9ApeStringPcPCc(copy, colon + 1);
        name = copy;
    }
    if (Strstr__9ApeStringPCcT1(name, L_256869) == 0) {
        name = Make__9ApeStringPCce(L_130260, L_256869, name);
    }
    return name;
}
