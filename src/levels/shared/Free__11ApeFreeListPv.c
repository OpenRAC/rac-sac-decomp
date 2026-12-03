/* Run the existing handlers in their original order. */

extern void Prepend__8ApeLListP12ApeLListNode(void *, void *);
extern void Remove__8ApeLListP12ApeLListNode(void *, void *);

void Free__11ApeFreeListPv(unsigned char *argument1, int argument2)
{
    Remove__8ApeLListP12ApeLListNode(argument1,(unsigned char *)(argument2 + -0x10));
    Prepend__8ApeLListP12ApeLListNode(argument1 + 0xc,(unsigned char *)(argument2 + -0x10));
}
