#include <chrono>
#include <iostream>

#include "LogAnalyzer.h"

int main() 
{
    const std::string filename = "data/test.log";
    //const std::vector<std::string> err_layers{"[INFO]", "[WARNING]", "[ERROR]", "else"};

    LogAnalyzer la1;

    auto start = std::chrono::steady_clock::now();
    la1.Analyze(filename);
    auto end = std::chrono::steady_clock::now();

    la1.PrintResult();

    auto us = std::chrono::duration_cast<std::chrono::microseconds>(end-start);
    std::cout << "us: " << us << '\n';

    return 0;
}
