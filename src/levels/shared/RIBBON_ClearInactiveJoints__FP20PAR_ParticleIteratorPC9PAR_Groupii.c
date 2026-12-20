/* RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the counts of the iterator's nodes up to the end of the output range
 * and trims the last node to the output position; clears every node when the
 * range is empty. Returns 1 when a range was output, else 0.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0EBDB0.c.
 */

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    char *data;
    unsigned short first;
    unsigned short count;
} Node;

extern int func_L01_166C30(void **output, Node *node, Node *stop, int stride, int float_offset);

int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(void **output, Node *head, int stride, int float_offset)
{
    Node *node = head->next;
    Node *p;
    Node *q;
    Node *end;
    int first;

    if (func_L01_166C30(output, node, node->prev, stride, float_offset) != 0) {
        end = (Node *)output[0];
        for (p = node; p != end; p = p->next)
            p->count = 0;
        first = ((char *)output[1] - p->data) / stride;
        p->count -= first - p->first;
        p->first = first;
        return 1;
    }
    for (q = head->next; q != head; q = q->next)
        q->count = 0;
    return 0;
}
