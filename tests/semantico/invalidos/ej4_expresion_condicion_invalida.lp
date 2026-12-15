// Ejemplo 4 (S4/S7): Expresión aritmética y condición inválidas
void main() {
    int a;
    a = "texto" + 5;
    if (a + 1) {
        println(a);
    }
}
