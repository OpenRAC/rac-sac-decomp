/* func_L01_05FEB8 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks whether a node is linked into the circular list headed by its
 * indexed entry in the list table.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/ENGINE/par/LEVEL_01_097208.c.
 */

typedef struct Node_L01 {
    unsigned char pad_00[8];
    struct Node_L01 *p_08;      /* 0x08 */
    struct Node_L01 *p_0C;      /* 0x0C */
    unsigned short h_10;        /* 0x10 */
} Node_L01;

typedef struct Entry_L01 {
    unsigned char pad_00[0x14];
    Node_L01 head;              /* 0x14: sentinel node of the list */
    unsigned char pad_28[4];    /* 0x28 */
} Entry_L01;                    /* stride 0x2C */

extern Entry_L01 D_L01_0032240C[];
extern int D_L01_0032500C;

int func_L01_05FEB8(Node_L01 *n)
{
    int idx;
    Entry_L01 *e;
    Node_L01 *p;
    Node_L01 *sent;

    if (n->p_08 == 0 || n->p_0C == 0) {
        return 0;
    }
    idx = n->h_10;
    if (idx < 0 || idx >= D_L01_0032500C) {
        return 0;
    }
    if (n->p_08 == n) {
        if (n->p_0C == n) {
            return 1;
        }
    }
    e = &D_L01_0032240C[idx];
    sent = &e->head;
    p = e->head.p_0C;
    while (p != sent) {
        if (p == n) {
            return 1;
        }
        p = p->p_0C;
    }
    return 0;
}
