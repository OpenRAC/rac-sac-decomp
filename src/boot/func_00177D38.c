int func_00177D38(unsigned int *word, unsigned int replacement)
{
    unsigned int previous = *word;

    *word = replacement;
    return (previous >> 8) & 1;
}
