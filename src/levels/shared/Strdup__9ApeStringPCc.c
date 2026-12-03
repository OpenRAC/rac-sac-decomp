/* Run the existing handlers in their original order. */

extern unsigned int Strlen__9ApeStringPCc(void *);
extern void * Strcpy__9ApeStringPcPCc(void *, void *);
extern void * _Alloc__6ApeMemUi10ApeMemPooli(unsigned int, int, int);

unsigned char * Strdup__9ApeStringPCc(unsigned char *argument1)
{
    unsigned int value2;
    unsigned char *value1;

    value2 = Strlen__9ApeStringPCc(argument1);
    value1 = _Alloc__6ApeMemUi10ApeMemPooli(value2 + 1,0,0x10);
    Strcpy__9ApeStringPcPCc(value1,argument1);
    return value1;
}
