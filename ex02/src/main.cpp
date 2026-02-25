/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:26:35 by cbotel            #+#    #+#             */
/*   Updated: 2026/02/05 13:42:27 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <deque>
#include <iomanip> // for std::fixed, std::setprecision
#include <cmath> // for std::log, std::ceil
#include "CompInt.hpp"
#include "ParseArgv.hpp"
#include "PmergeMe.hpp"

const char* RED    = "\033[31m";
const char* GREEN  = "\033[32m";
const char* YELLOW = "\033[38;5;220m";
const char* BLUE = "\033[34m";
const char* RESET  = "\033[0m";

// HELPERS
template <typename Container>
void printVerification(PmergeMe<Container>& sorter, const std::string& type) {
	if (sorter.isSorted()) {
		std::cout << GREEN << "[OK] " << type << " is sorted correctly." << RESET << std::endl;
	} else {
		std::cerr << RED << "[KO] " << type << " is NOT sorted!" << RESET << std::endl;
	}
}

int getTheoreticalLimit(int n) {
	if (n <= 0)
		return 0;

	// log2(n!) = sum(log2(1) + log2(2) + ... + log2(n))
	double logSum = 0;
	for (int i = 1; i <= n; i++) {
		logSum += std::log(i) / std::log(2); // std::log() is base e --> log2(i)
	}

	// limit is ceiling of that sum, because you can't do fraction of comparison
	return static_cast<int>(std::ceil(logSum));
}

int main(int argc, char* argv[])
{
	if (argc < 2) {
		std::cerr << "Error: No input provided." << std::endl;
		return 1;
	}

	try {
		std::vector<int> buffer = ParseArgv::parseArgv(argc, argv);
		// create contestants
		std::vector<CompInt> inputVec(buffer.begin(), buffer.end());
		std::deque<CompInt> inputDeq(buffer.begin(), buffer.end());

		// Vector
		PmergeMe<std::vector<CompInt> > vecSorter(inputVec);
		std::cout << BLUE << "Processing Vector..." << RESET << std::endl;
		vecSorter.display(std::string(RED) + "Before: " + RESET, 15);
		gComparisons = 0;
		vecSorter.sort();
		size_t vecComp = gComparisons;
		vecSorter.display(std::string(BLUE) + "After: " + RESET, 15);
		printVerification(vecSorter, "Vector");

		// Deque
		PmergeMe<std::deque<CompInt> > deqSorter(inputDeq);
		std::cout << BLUE << "\nProcessing Deque..." << RESET << std::endl;
		deqSorter.display(std::string(RED) + "Before: " + RESET, 15);
		gComparisons = 0;
		deqSorter.sort();
		size_t deqComp = gComparisons;
		deqSorter.display(std::string(BLUE) + "After: " + RESET, 15);
		printVerification(deqSorter, "Deque");

		// Results & timing
		std::cout << std::endl;
		std::cout << "Time to process a range of " << inputVec.size()
				<< " elements with std::vector : " << BLUE
				<< std::fixed << std::setprecision(5) << vecSorter.getTime() << " us" << RESET << std::endl;
		std::cout << "Time to process a range of " << inputDeq.size()
				<< " elements with std::deque  : " << BLUE
				<< std::fixed << std::setprecision(5) << deqSorter.getTime() << " us" << RESET << std::endl;
		std::cout << BLUE << "\nNumber of comparisons" << RESET << std::endl;
		std::cout << "Vector:     " << vecComp << " comparisons" << std::endl;
		std::cout << "Deque:      " << deqComp << " comparisons" << std::endl;
		size_t limit = getTheoreticalLimit(inputVec.size());
		std::cout << "Target:     " << limit << " comparisons (Theoretic Lower Bound)" << std::endl;

		double achieved = (static_cast<double>(vecComp) + static_cast<double>(deqComp)) / 2.0;
		double limitD = static_cast<double>(limit);
		double overhead = achieved - limitD;
		double overheadPct = 100.0 * overhead / limitD;
		double efficiency = 100.0 * limitD / achieved;
		char sign = (overhead >= 0.0) ? '+' : '-';
		const char* color;
		if (inputVec.size() <= 21) {
			if (overhead <= 0)
				color = GREEN;
			else if (overhead <= 1)
				color = YELLOW;
			else
				color = RED;
		}
		else {
			if (overheadPct < 0.2)
				color = GREEN;
			else if (overheadPct <= 0.5)
				color = YELLOW;
			else
				color = RED;
		}
		std::cout << std::fixed << std::setprecision(3);
		std::cout << "Overhead:  " << color << sign << std::abs(static_cast<int>(overhead))
				<< " (" << overheadPct << "%)" << RESET << std::endl;
		std::cout << "Efficiency: " << color << efficiency << "% of optimal" << RESET << std::endl;

	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
}
