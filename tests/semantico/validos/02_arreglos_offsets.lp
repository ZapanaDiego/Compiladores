// Arreglos 1D y 2D (prefijos y postfijos) y verificación de offsets
void main() {
    int[3][4] matriz;
    float vector[5];
    char letras[2];
    int i, j;

    i = 1;
    j = 2;
    matriz[i][j] = 42;
    vector[0] = 1.5;
    vector[1] = matriz[i][j];
    letras[0] = 'A';
    letras[1] = 'B';
    println(matriz[i][j], vector[1], letras[0]);
    return;
}
