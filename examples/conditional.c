// Conditional test
int abs(int x) {
    if (x < 0) {
        return 0 - x;
    } else {
        return x;
    }
}

int main() {
    return abs(-5);
}
