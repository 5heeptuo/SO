int
win(int a, int b) {
    /*
     * Aquesta funció retorna 1 si guanya a, 2 si guanya b, 0 si hi ha empat.
     * a i b només poden pendre valors 1 (rock), 2 (paper)  o 3 (scissor).
     */
    int r = (a - b + 3) % 3;
    if ((a<1) || (a>3)) r = -1;
    if ((b<1) || (b>3)) r = -2;
    return r;
}

