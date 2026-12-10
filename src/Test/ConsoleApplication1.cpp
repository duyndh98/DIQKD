// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <random>
#include <map>
#include <thread>
#include <vector>

void ExperimentWithNoise(uint8_t noise_pct, size_t n_rounds, size_t n_experiments, const std::string& ec_algo);

#pragma comment (lib, "StaticLib1.lib")

int main(int argc, char* argv[])
{
    srand(time(0));

    size_t n_experiments = 20;// 100;
    size_t n_rounds = 1e6;
    size_t start_noise_pct = 15;
    size_t end_noise_pct = 101;// start_noise_id + 1;
    std::string ec_algo = "test"; // original

    if (argc > 5)
    {
        n_experiments = std::atoi(argv[1]);
        n_rounds = std::atoi(argv[2]);
        start_noise_pct = std::atoi(argv[3]);
        end_noise_pct = std::atoi(argv[4]);
        ec_algo = argv[5];
    }

    std::cout << "n_experiments: " << n_experiments << std::endl;
    std::cout << "n_rounds: " << n_rounds << std::endl;
    std::cout << "start_noise_pct: " << start_noise_pct << std::endl;
    std::cout << "end_noise_pct: " << end_noise_pct << std::endl;
    std::cout << "ec_algo: " << ec_algo << std::endl;

    for (size_t noise_pct = start_noise_pct; noise_pct < end_noise_pct; noise_pct++)
    {
        try
        {
            std::cout << "noise_pct: " << noise_pct << std::endl;

            ExperimentWithNoise(noise_pct, n_rounds, n_experiments, ec_algo);
        }
        catch (...)
        {

        }
    }

	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
