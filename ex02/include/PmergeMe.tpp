/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.tpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:35:45 by cbotel            #+#    #+#             */
/*   Updated: 2026/02/04 15:43:44 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

// --- CONST & DEST ---
template <typename Container>
PmergeMe<Container>::PmergeMe() : time_(0) {}

template <typename Container>
PmergeMe<Container>::PmergeMe(const Container& input) : data_(input), time_(0) {}

template< typename Container>
PmergeMe<Container>::PmergeMe(const PmergeMe& other) {
	*this = other;
}

template< typename Container>
PmergeMe<Container>& PmergeMe<Container>::operator=(const PmergeMe& other) {
	if (this != &other) {
		this->data_ = other.data_;
		this->time_ = other.time_;
	}
	return *this;
}

template< typename Container>
PmergeMe<Container>::~PmergeMe() {}

// --- GENERATE JACOBSTHAL ---
template< typename Container>
size_t PmergeMe<Container>::getJacobsthal_(size_t n) {
	if (n == 0) // J_0
		return 0;
	if (n == 1) // J_1
		return 1;

	size_t prev = 0;
	size_t curr = 1;

	for (size_t i = 2; i <= n; ++i) {
		size_t next = curr + (2 * prev); // J_n = J_[n-1] + 2 * J_[n-2]
		prev = curr;
		curr = next;
	}
	return curr;
}

// --- INSERT & BINARY SEARCH ---
// std::lower_bound implements Binary Search Algorithm:
// looks at middle element between between begin and limit
// if middle < value --> right half
// if middle >= value --> left half ... repeat
template< typename Container>
void PmergeMe<Container>:: insertAtBinaryPos_(Container& target, typename Container::value_type value, typename Container::iterator limit) {
	typename Container::iterator pos = std::lower_bound(target.begin(), limit, value);
	target.insert(pos, value);
}

// --- FORD JOHNSON ---
template <typename Container>
void PmergeMe<Container>::mergeInsertionSort_(Container& container) {
	// --- BASE CASE ---
	if (container.size() <= 1)
		return;

	// --- ODD NBR ELEMENTS ---
	bool hasStraggler = false;
	typename Container::value_type straggler = 0;
	if (container.size() % 2 != 0) {
		hasStraggler = true;
		straggler = container.back();
		container.pop_back();
	}

	// --- CREATE PAIRS ---
	std::vector<std::pair<typename Container::value_type, typename Container::value_type> > pairs; // (higher, lower), could also be (<int, int>
	for (size_t i = 0; i < container.size(); i += 2) {
		typename Container::value_type v1 = container[i];
		typename Container::value_type v2 = container[i + 1];
		if (v1 > v2)
			pairs.push_back(std::make_pair(v1, v2));
		else
			pairs.push_back(std::make_pair(v2, v1));
	}
	// --- HIGHER VALUES ---
	// push higher values of pairs into new container and sort recursively
	Container higherVals;
	for (size_t i = 0; i < pairs.size(); i++) {
		higherVals.push_back(pairs[i].first);
	}
	mergeInsertionSort_(higherVals); // now higher values are fully sorted
	// --- LOWER VALUES ---
	// match pairs again and create sorted equivalent of lower values
	Container pendChain;
	for (size_t i = 0; i < higherVals.size(); i++) { // iterate through winners
		for (size_t j = 0; j < pairs.size(); j++) { // find matching pair
			if (pairs[j].first == higherVals[i]) {
				pendChain.push_back(pairs[j].second);
				pairs[j].first = -1; // CRITICAL for duplicates: 'burn' pair, so it doesn't get picked again
				break; // if found, stop searching for this one
			}
		}
	}
	// --- CREATE MAIN ---
	// higherVals is reference for looking up partners
	Container mainChain = higherVals; // mainChain will become final seq which we sort-insert into

	// first element in pend is free, because b1 < a1, insert back to mainChain
	size_t insertedCount = 0;
	if (!pendChain.empty()) {
		mainChain.insert(mainChain.begin(), pendChain[0]);
		insertedCount++;
	}

	// --- JACOBSTHAL INSERTION ---
	size_t jacobIndex = 3; // "0 1 1 3" --> we handled the first element already (effectively J_1)
	while (insertedCount < pendChain.size()) {
		size_t nextIndex = getJacobsthal_(jacobIndex);
		if (nextIndex > pendChain.size())
			nextIndex = pendChain.size();
		for (size_t i = nextIndex; i > insertedCount; i--) { // reverse insert from index[Jacobsthal]
			typename Container::value_type valToInsert = pendChain[i - 1];
			// lookup: higherVals[n] corresponds to pendChain[n]
			typename Container::value_type correspHigher = higherVals[i - 1];
			// find where winner is in mainChain
			typename Container::iterator pos = std::find(mainChain.begin(), mainChain.end(), correspHigher);
			// insert, using pos[higher partner] as limit
			insertAtBinaryPos_(mainChain, valToInsert, pos);
		}
		insertedCount = nextIndex;
		jacobIndex++;
	}

	// --- INSERT STRAGGLER ---
	if (hasStraggler)
		insertAtBinaryPos_(mainChain, straggler, mainChain.end());
	container = mainChain;
}

template <typename Container>
void PmergeMe<Container>::sort() {
	std::clock_t start = std::clock();
	this->mergeInsertionSort_(this->data_);
	std::clock_t end = std::clock();
	// calc duration in Microseconds: (Ticks / Ticks_Pers_Sec) * 1.000.000
	double duration = static_cast<double>(end - start) / CLOCKS_PER_SEC;
	this->time_ = duration * 1000000.0;
}

template <typename Container>
void PmergeMe<Container>::display(const std::string& prefix, size_t limit) const {
	// print label (e.g. "Before: ")
	std::cout << prefix;

	// safety: if container < limit, print everything
	if (data_.size() <= limit || limit <= 7) {
		for (typename Container::const_iterator it = data_.begin(); it != data_.end(); ++it) {
			std::cout << *it << " ";
		}
	}
	else { // print limit - 3
		typename Container::const_iterator it = data_.begin();
		for (size_t i = 0; i < limit - 3; ++i) {
			std::cout << *it << " ";
			++it;
		}
		std::cout << "[...]";
		// jump to end and print last three
		it = data_.end();
		it -= 3;
		while (it != data_.end()) {
			std::cout << *it << " ";
			++it;
		}
	}

	std::cout << std::endl;
}

template <typename Container>
bool PmergeMe<Container>::isSorted() const {
	if (data_.size() <= 1)
		return true;

	typename Container::const_iterator it = data_.begin();
	typename Container::const_iterator next = it;
	++next;

	while (next != data_.end()) {
		if (*next < *it) // If current is smaller than previous, it's not sorted
			return false;
		++it;
		++next;
	}
	return true;
}
