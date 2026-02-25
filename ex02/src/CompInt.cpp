/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CompInt.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 16:54:32 by cbotel            #+#    #+#             */
/*   Updated: 2026/01/28 18:41:05 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CompInt.hpp"

// initialize global counter
size_t gComparisons = 0;

CompInt::CompInt() : value_(0) {}
CompInt::CompInt(int value) : value_(value) {}
CompInt::CompInt(const CompInt& other) : value_(other.value_) {}
CompInt& CompInt::operator=(const CompInt& other) {
	if (this != &other)
		this->value_ = other.value_;
	return *this;
}
CompInt::~CompInt() {}

int CompInt::getValue() const {
	return value_;
}

// overload comparison operators
bool CompInt::operator<(const CompInt& other) const {
	gComparisons++;
	return this->value_ < other.value_;
}
bool CompInt::operator>(const CompInt& other) const {
	gComparisons++;
	return this->value_ > other.value_;
}
bool CompInt::operator<=(const CompInt& other) const {
	gComparisons++;
	return this->value_ <= other.value_;
}
bool CompInt::operator>=(const CompInt& other) const {
	gComparisons++;
	return this->value_ >= other.value_;
}
// equality should not count towards comparison count because we're aiming for aproximation and
// Ford-Johnson is designed to minimize comparisons that determine the order of elements (sorting comparisons)
bool CompInt::operator==(const CompInt& other) const {
	return this->value_ == other.value_;
}
bool CompInt::operator!=(const CompInt& other) const {
	return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const CompInt& n) {
	os << n.getValue();
	return os;
}
