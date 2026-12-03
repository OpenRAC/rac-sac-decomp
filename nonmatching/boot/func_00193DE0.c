/* SCUS_976.23 0x00193DE0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00193DEC (24 bytes linked). Recheck accesses and
 * their order before retrying.
 */

struct PairState {
    unsigned char reserved[0xC];
    void *first;
    void *second;
};

extern struct PairState D_0028FD98;

void *func_00193DE0(void *first, void *second)
{
    void *previous = D_0028FD98.first;

    D_0028FD98.second = second;
    D_0028FD98.first = first;
    return previous;
}
