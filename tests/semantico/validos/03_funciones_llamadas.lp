// Funciones con parámetros, retorno, ámbitos independientes y llamadas func
int suma(int a, int b) {
    int r;
    r = a + b;
    return r;
}

void mostrar(int x) {
    int r;
    r = x * 2;
    println("Doble:", r);
    return;
}

void main() {
    int a, b, total;
    a = 4;
    b = 6;
    total = func suma(a, b);
    func mostrar(total);
    return;
}
