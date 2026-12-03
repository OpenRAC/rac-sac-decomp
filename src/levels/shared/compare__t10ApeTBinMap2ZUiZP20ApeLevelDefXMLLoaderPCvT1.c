/* Compare the unsigned keys stored at the start of the two entries. */

int compare__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderPCvT1(
    const void *left, const void *right)
{
    unsigned int first = *(const unsigned int *)left;
    unsigned int second = *(const unsigned int *)right;

    return first > second ? 1 : first < second ? -1 : 0;
}
