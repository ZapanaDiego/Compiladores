// Conversión implícita permitida: int -> float
float escalar(float factor, int base) {
    float res;
    res = factor * base + 1;
    return base;
}

void main() {
    int n;
    float x, y;
    n = 5;
    x = n;
    y = func escalar(n, 3);
    if (x == n && y > n) {
        println(x, y);
    }
    return;
}
