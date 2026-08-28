#include <iostream>

int main() {

    for (int x = -5; x <= 5; x++) printf("(%d % 9) = %d\n", x, (x%9));

    return 0;
}