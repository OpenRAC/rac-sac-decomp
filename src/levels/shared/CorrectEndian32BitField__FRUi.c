/* Run the existing handlers in their original order. */

extern void ByteReverse__FRUc(void *);

void CorrectEndian32BitField__FRUi(unsigned char *argument1)
{
    ByteReverse__FRUc(argument1);
    ByteReverse__FRUc(argument1 + 1);
    ByteReverse__FRUc(argument1 + 2);
    ByteReverse__FRUc(argument1 + 3);
}
