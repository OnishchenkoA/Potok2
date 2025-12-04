#include "stdafx.h"
#include <thread> 
#include <iostream>  
#include <vector>   
#include <chrono>  
#include <atomic>  
#include <iomanip>  
#include <Windows.h>

void addVectors(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result,
	size_t start, size_t end) {
	for (size_t i = start; i < end; ++i) {
		result[i] = a[i] + b[i];
	}
}
 
double measureTime(size_t size, size_t threads) {
	std::vector<double> a(size), b(size), result(size);
	for (size_t i = 0; i < size; ++i) {
		a[i] = static_cast<double>(rand()) / RAND_MAX;
		b[i] = static_cast<double>(rand()) / RAND_MAX;
	}
	auto start = std::chrono::high_resolution_clock::now();
	std::vector<std::thread> threadPool;
	size_t chunkSize = size / threads;
	for (size_t i = 0; i < threads; ++i) {
		size_t startIndex = i * chunkSize;
		size_t endIndex = (i == threads - 1) ? size : (startIndex + chunkSize);
		threadPool.emplace_back(addVectors, std::ref(a), std::ref(b), std::ref(result), startIndex, endIndex);
	}
	for (auto& th : threadPool) {
		th.join();
	}
	auto end = std::chrono::high_resolution_clock::now();
	return std::chrono::duration<double>(end - start).count();
}

int main() {
	setlocale(LC_ALL, "Russian");
	std::cout << thread::hardware_concurrency() << std::endl;
	std::vector<size_t> sizes = { 1000, 10000, 100000, 1000000 };
	std::vector<size_t> threads = { 1, 2, 4, 8, 16 };
	std::cout << "         ";
	for (size_t size : sizes) {
		std::cout << std::setw(12) << size;
	}
	std::cout << std::endl;
	for (size_t t : threads) {
		std::cout << std::setw(6) << t << " потоков";
		for (size_t size : sizes) {
			double time = measureTime(size, t);
			std::cout << std::setw(10) << std::fixed << std::setprecision(6) << time << "s";
		}
		std::cout << std::endl;
	}
	return 0;
}

