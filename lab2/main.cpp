#include <iostream>
#include <math.h>
#include <fstream>

const int kNrectangles = 1500;

union float_un{
    float f;
    uint32_t u;
};

void uint_to_bin(uint32_t n, bool all_bits = false) {
    uint32_t bitmask = 1U << (sizeof(uint32_t)*8 - 1);
    if (!all_bits)
    {
        while (!(n & bitmask))
        {
            bitmask >>= 1;
        }
    }
    
    while (bitmask)
    {
        std::cout << ((n & bitmask) ? 1 : 0);
        bitmask >>= 1;
    }
    std::cout << '\n';
    
}

void float_to_bin(float f) {
    float_un u;
    u.f = f;
    uint_to_bin(u.u, true);
}

double numeric_integral(float (*f)(float), float a, float b, int n) {
    double I = 0.0f;
    double curr = a;
    double step = (b - a) / n;
    for (int i = 0; i < n; i++) {
        I += f(curr - 0.5f * step) * step;
        curr += step;
    }
    return I;
}

void task0()
{
    uint32_t num = 5;
    uint_to_bin(num);
    std::cout << '\n';
}

void task1()
{
    float_to_bin(3.14f);
}

void task2()
{
    float f = 10.0f;
    for (int i = 0; i < 12; i++)
    {
        std::cout << '\n' << f << '\n';

        float_to_bin(f);

        f *= 10.0f;
    }
}

void task3()
{
    float f = 10.0f;

    int cnt = 0;

    while (f < 2e7f)
    {
        f += 1.0f;
        cnt++;
        if (cnt % 10000000 == 0)
            std::cout << cnt << '\n';
    }
    std::cout << "finished\n";
}

void task4()
{
    for (int i = 0; i < kNrectangles; i++)
        if (i % 100 == 0)
            std::cout << (float)numeric_integral(sin, 0, M_PI, i) << '\n';
}

void for_graphs()
{
    std::ofstream ofs("data.csv");
    for (int i = -10000; i < 10000; i++)
    {
        ofs << i * 0.001 << ", ";
    }
    ofs << "\b\b\n";
    for (int i = -10000; i < 10000; i++)
    {
        ofs << sin(i * 0.001) << ", ";
    }
    ofs << "\b\b\n";
    for (int i = -10000; i < 10000; i++)
    {
        ofs << cos(i * 0.001) << ", ";
    }
    ofs << "\b\b\n";
    for (int i = -10000; i < 10000; i++)
    {
        ofs << -cos(i * 0.001) << ", ";
    }
    ofs << "\b\b\n";

    for(int i = 0; i < kNrectangles; i++)
    {
        ofs << i << ", ";
    }
    ofs << "\b\b\n";
    for (int i = 0; i < kNrectangles; i++)
    {
        ofs << numeric_integral(sin, 0, M_PI, i) << ", ";
    }
    ofs.close();
}

int main(void)

{
    task0();
    task1();
    task2();
    task4();
    for_graphs();

    task3(); 
     /*пункт 3 из лабы я запустил последним т.к там у нас живет бесконечный цикл(оно так надо по заданию)*/
    return 0;
}