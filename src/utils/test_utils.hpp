#pragma once
#include <string>
#include <random>

namespace stdac
{

class rnd_helper
{
public:
	rnd_helper();
public:
	int random_range(int from, int to); // [from, to]
	int64_t random_range64(int64_t from, int64_t to); // [from, to]
	double random_float(); // [0, 1)
    bool random_bool();
	std::string random_string(const int avg_length);
	std::string random_string(const int min_length, const int max_length);
private:
	std::random_device m_device;
    std::mt19937       m_engine;
};

}
