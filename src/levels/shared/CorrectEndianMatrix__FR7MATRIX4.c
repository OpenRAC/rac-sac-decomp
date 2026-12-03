/* Run the existing handlers in their original order. */

extern void CorrectEndianVec4__FR4VEC4(void *);

void CorrectEndianMatrix__FR7MATRIX4(unsigned int *argument1)
{
    CorrectEndianVec4__FR4VEC4(argument1);
    CorrectEndianVec4__FR4VEC4(argument1 + 4);
    CorrectEndianVec4__FR4VEC4(argument1 + 8);
    CorrectEndianVec4__FR4VEC4(argument1 + 0xc);
}
