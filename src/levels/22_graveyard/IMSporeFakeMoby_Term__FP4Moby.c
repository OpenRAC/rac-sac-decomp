/* Adapted from Submarine_Term, originally ported from OpenRAC/rac5-sm-decomp. */

struct Link {
    struct Link *next;
    unsigned char reserved[0x10];
    struct Link *previous;
};

struct Node {
    unsigned char reserved[0x8];
    struct Link link;
};

struct Moby {
    unsigned char reserved[0x58];
    struct Node *node;
};

void IMSporeFakeMoby_Term__FP4Moby(struct Moby *moby)
{
    struct Link *link = &moby->node->link;
    struct Link *previous = link->previous;

    if (previous != 0) {
        previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}
