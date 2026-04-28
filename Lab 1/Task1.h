#pragma once
#include <cmath>

using namespace std;
template <typename T>
T absInt(T x) {
	return (x< 0) ? -x : x;
}
template <typename T>
void swapChar(T& a, T& b) {
	T temp = a;
	a = b;
	b = temp;
}
template <typename T>
T divideInt(T a, T b) {
	if (b == 0)
		return -1;
	else
		return a / b;

}
template <typename T>
T factInt(T n) {
	if(n<0)
		return -1;
	int product = 1;
	for (int i = 1; i <= n; i++) {
		product = product * i;
	}
	return product;
}
double FactorialDouble(double n) {
	return tgamma(n + 1);
}
