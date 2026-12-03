/* Run the existing handlers in their original order. */

extern void CorrectEndianVec3__FR4VEC3(void *);

void CorrectEndianMGDPrimAABB__FR12MGD_PrimAABB(unsigned int *argument1)
{
    CorrectEndianVec3__FR4VEC3(argument1);
    CorrectEndianVec3__FR4VEC3(argument1 + 3);
}
