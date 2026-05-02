#include "calculator.h"

int main()
{
    int a = 10, b = 5;

    int r1 = add(a, b);
    int r2 = sub(a, b);
    int r3 = mul(a, b);
    int r4 = divi(a, b);

    while (1);  // infinite loop (bare-metal style)

    return 0;
}