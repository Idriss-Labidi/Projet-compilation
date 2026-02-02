// Example 1: Simple function with arithmetic
int add(int a, int b) {
    return a + b;
}

// Example 2: Factorial using loop
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i = i + 1) {
        result = result * i;
    }
    return result;
}

// Example 3: Maximum of two numbers
int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

// Example 4: Main function
int main() {
    int x = 5;
    int y = 10;
    return add(x, y);
}
