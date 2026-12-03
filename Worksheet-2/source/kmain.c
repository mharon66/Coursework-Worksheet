volatile int sum_result;
volatile int multiply_result;
volatile int larger_result;

int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}

int multiply_two(int num1, int num2)
{
    return num1 * num2;
}

int larger_of_two(int num1, int num2)
{
    if (num1 > num2)
    {
        return num1;
    }

    return num2;
}

void kmain(void)
{
    sum_result = sum_of_three(1, 2, 3);
    multiply_result = multiply_two(4, 5);
    larger_result = larger_of_two(7, 9);
}
