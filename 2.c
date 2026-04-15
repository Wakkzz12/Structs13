#include <stdio.h>

typedef struct {
    float real;
    float imag;
} Complex;

Complex addComplex(Complex c1, Complex c2) {
    Complex sum;
    sum.real = c1.real + c2.real;
    sum.imag = c1.imag + c2.imag;
    return sum;
}

Complex inputComplex() {
    Complex c;
    printf("Enter real part: ");
    scanf("%f", &c.real);
    printf("Enter imaginary part: ");
    scanf("%f", &c.imag);
    return c;
}

int main() {
    Complex num1, num2, result;

    printf("Enter first complex number:\n");
    num1 = inputComplex();

    printf("Enter second complex number:\n");
    num2 = inputComplex();

    result = addComplex(num1, num2);

    printf("Sum = %.2f + %.2fi\n", result.real, result.imag);

    return 0;
}
