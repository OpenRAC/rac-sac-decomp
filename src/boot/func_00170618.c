short func_00170618(short character)
{
    if ((unsigned int)(character - 'A') < 26)
        character += 'a' - 'A';
    return character;
}
