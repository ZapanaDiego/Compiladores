// S7: Condiciones no booleanas en if y while
void main() {
    int a;
    a = 3;
    if (a + 1) {
        println(a);
    }
    while (a) {
        a = a - 1;
    }
}
