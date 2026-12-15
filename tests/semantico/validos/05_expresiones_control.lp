// Expresiones aritméticas, módulo entero, lógicas, relacionales y control
void main() {
    int a, b, resto;
    float prom;
    boolean cond;

    a = 15;
    b = 4;
    resto = a % b;
    prom = (a + b) / 2.0;
    cond = (a > b) && !(resto == 0) || (prom >= 5.0);

    if (cond) {
        while (a > 0 && b != 0) {
            a = a - 3;
        }
    } else {
        println("Rama falsa");
    }
    return;
}
