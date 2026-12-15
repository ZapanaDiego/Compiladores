// S9: Llamadas inválidas (inexistente, aridad incorrecta, tipo incompatible)
int sumar(int a, int b) {
    return a + b;
}

void main() {
    int r;
    r = func noExiste(1);
    r = func sumar(1);
    r = func sumar(1, 2.5);
}
