// S8: Índice no entero, indexar escalar y sobre-indexación
void main() {
    int v[5];
    int escalar;
    float f;
    f = 1.5;
    escalar = 2;
    v[f] = 10;
    escalar[0] = 5;
    v[0][1] = 3;
}
