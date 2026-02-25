/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:35:55 by cbotel            #+#    #+#             */
/*   Updated: 2026/01/28 18:44:31 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <vector>
# include <deque>
# include <algorithm> // for std::lower_bound, std::is_sorted
# include <ctime> // for clock(), clock_t

template <typename Container>
class PmergeMe
{
	public:
		PmergeMe();
		PmergeMe(const Container& input);
		PmergeMe(const PmergeMe& other);
		PmergeMe& operator=(const PmergeMe& other);
		~PmergeMe();

		void sort(); // runs the sort and measures time
		void display(const std::string& prefix, size_t limit) const;

		// demo helpers
		double getTime() const {
			return time_;
		}
		bool isSorted() const;

	private:
		Container data_;
		double time_;

		// --- Ford-Johnson logic---
		// main recursive function, pass container by reference to sort in place
		void mergeInsertionSort_(Container& seq);
		// insert elements using binary search
		// (uses 'typename' because Container::iterator depends on template parameter)
		void insertAtBinaryPos_(Container& target, typename Container::value_type value, typename Container::iterator limit);
		// generates Jacobsthal sequence --> returns size of next insert group
		size_t getJacobsthal_(size_t n); // size_t corresponds to index/size
};

# include "PmergeMe.tpp"

#endif
