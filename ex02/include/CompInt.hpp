/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CompInt.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 16:39:08 by cbotel            #+#    #+#             */
/*   Updated: 2026/01/28 18:46:00 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMPINT_HPP
# define COMPINT_HPP

#include <iostream>

// declare global counter
extern size_t gComparisons;

class CompInt {
	public:
		CompInt();
		CompInt(int value);
		CompInt(const CompInt& other);
		CompInt& operator=(const CompInt& other);
		~CompInt();

		int getValue() const;

		// overload comparison operators to include count
		bool operator<(const CompInt& other) const;
		bool operator>(const CompInt& other) const;
		bool operator<=(const CompInt& other) const;
		bool operator>=(const CompInt& other) const;
		// not changed, but needed because not automatically
		bool operator==(const CompInt& other) const;
		bool operator!=(const CompInt& other) const;

	private:
		int value_;
};

// global scope outside class
std::ostream& operator<<(std::ostream& os, const CompInt& n);

#endif
