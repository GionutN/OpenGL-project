#pragma once

#include <memory>

static constexpr float pi = 3.14159265358f;
static constexpr float pi_2 = 1.57079632679f;
static constexpr float tau = 6.28318530f;

template<typename T>
using Scope = std::unique_ptr<T>;

template<typename T>
using Ref = std::shared_ptr<T>;

template<typename T>
static T clamp(T x, T a, T b)
{
	if (a > b) {
		T temp = a;
		a = b;
		b = temp;
	}

	if (x < a)
		return a;
	if (x > b)
		return b;
	return x;
}