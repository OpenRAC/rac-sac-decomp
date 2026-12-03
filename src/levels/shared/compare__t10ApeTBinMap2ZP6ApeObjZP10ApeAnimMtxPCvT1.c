/* Compare the pointer key addresses stored at the start of the two entries. */

int compare__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxPCvT1(
    const void *left, const void *right)
{
    unsigned int first = (unsigned int)*(void *const *)left;
    unsigned int second = (unsigned int)*(void *const *)right;

    return first > second ? 1 : first < second ? -1 : 0;
}
