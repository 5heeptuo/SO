int win(int a, int b)
{
    if (a < 1 || a > 3 || b < 1 || b > 3)
        return -1;

    if (a == b)
        return 0;

    if ((a == 1 && b == 3) ||
        (a == 2 && b == 1) ||
        (a == 3 && b == 2))
        return 1;

    return 2;
}