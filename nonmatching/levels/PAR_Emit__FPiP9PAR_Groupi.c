/* PAR_Emit__FPiP9PAR_Groupi -- 148 bytes. LEVEL1.REL 0x0604E8 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * invented/register names, untouched field, redundant alias: locals s0/s1
 * (register names) and a0/a1/a2 params, 's0 = a1' alias copy, struct
 * PAR_Node with f_NN fields and untouched f_14, casts through PAR_Node for
 * char* entries.
 *
 * Emits one particle slot from the group's table through a helper, then
 * links the slot into the group's list when the list head is empty.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/01_pokitaru/ENGINE/par/PAR_Emit__FPiP9PAR_Groupi_LEVEL_01.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct PAR_Node {
    int f_00;
    struct PAR_Node *f_04;
    struct PAR_Node *f_08;
    struct PAR_Node *f_0C;
    unsigned short f_10;
    unsigned short f_12;
    int f_14;
};

extern char D_L01_0032240C[];
extern char *func_L01_05FF50(int *a0, struct PAR_Node *a1, char *a2, int a3);

char *PAR_Emit__FPiP9PAR_Groupi(int *a0, struct PAR_Node *a1, int a2)
{
    struct PAR_Node *s0;
    char *s1;
    char *node;
    char *r;

    s0 = a1;
    s1 = D_L01_0032240C + s0->f_10 * 44;
    r = func_L01_05FF50(a0, s0, s1, a2);
    if (s0->f_04 != s0) {
        if (s0->f_08 == s0) {
            node = s1 + 0x14;
            if ((char *)s0->f_08 != node) {
                s0->f_0C = (struct PAR_Node *)node;
                s0->f_08 = ((struct PAR_Node *)node)->f_08;
                ((struct PAR_Node *)(((struct PAR_Node *)node)->f_08))->f_0C = s0;
                ((struct PAR_Node *)node)->f_08 = s0;
            }
        }
    }
    return r;
}
