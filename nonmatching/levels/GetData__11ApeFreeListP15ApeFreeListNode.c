/* GetData__11ApeFreeListP15ApeFreeListNode -- 56 bytes. FE.REL 0x0EA608 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 1 of 14 words differ.
 * Retail calls the offset query with the argument register untouched and
 * leaves the call's delay slot empty, while the attempt copies the saved
 * node pointer back into the argument register inside the delay slot. The
 * rest of the function matches. Mismatch class: argument-register setup and
 * delay-slot scheduling.
 *
 * Returns null for a null node, otherwise the node address advanced by the
 * offset that the node's offset query reports.
 *
 * Reopen when the real node type and the free list's other accessors are
 * available, so the parameter can be typed as the node pointer with a cast
 * only for the addition, since the if/else, ternary, swapped-branch and
 * local-copy forms already tried all give the same copy.
 */
extern int GetOffset__15ApeFreeListNode(char *self);

void *GetData__11ApeFreeListP15ApeFreeListNode(char *self)
{
    char *result;

    if (self == 0) {
        result = 0;
    } else {
        result = self + GetOffset__15ApeFreeListNode(self);
    }
    return result;
}
