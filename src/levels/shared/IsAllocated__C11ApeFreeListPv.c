/* Forward the operation to the existing handler. */

extern unsigned int IsInList__C8ApeLListP12ApeLListNode(void *, void *);

unsigned int IsAllocated__C11ApeFreeListPv(unsigned int *argument1, int argument2)
{
    return IsInList__C8ApeLListP12ApeLListNode(argument1, (unsigned int *)(argument2 + -0x10));
}
