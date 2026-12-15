// Programa semántico integral: funciones, arreglos, tipos y control
float calcularPromedio(int sumaTotal, int cantidad) {
    float p;
    p = sumaTotal / 2.0;
    if (cantidad > 0) {
        p = sumaTotal / cantidad;
    }
    return p;
}

void imprimirEstado(boolean aprobado, char grado) {
    if (aprobado) {
        println("Aprobado:", grado);
    } else {
        println("Desaprobado:", grado);
    }
    return;
}

void main() {
    int notas[3];
    int i, acum;
    float promedio;
    boolean ok;
    char categoria;

    notas[0] = 14;
    notas[1] = 16;
    notas[2] = 18;
    acum = 0;
    i = 0;
    while (i < 3) {
        acum = acum + notas[i];
        i = i + 1;
    }

    promedio = func calcularPromedio(acum, 3);
    ok = promedio >= 11.0;
    categoria = 'A';
    func imprimirEstado(ok, categoria);
    return;
}
