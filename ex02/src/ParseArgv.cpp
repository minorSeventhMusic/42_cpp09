/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ParseArgv.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 14:00:44 by cbotel            #+#    #+#             */
/*   Updated: 2026/01/27 14:49:01 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ParseArgv.hpp"
#include <stdexcept>

std::vector<int> ParseArgv::parseArgv(int argc, char* argv[]) {
	std::vector<int> buffer;

	for (int i = 1; i < argc; i++) {
		std::stringstream strstr(argv[i]);
		std::string token;

		while (strstr >> token) {
			if (!isPositiveInt_(token))
				throw std::invalid_argument("Invalid input found: " + token);
			long val = std::atol(token.c_str());
			if (val > INT_MAX || val < 0)
				throw std::out_of_range("Number out of range: " + token);
			buffer.push_back(static_cast<int>(val));
		}
	}

	if (buffer.empty())
		throw std::invalid_argument("No numbers provided.");

	return buffer;
}

bool ParseArgv::isPositiveInt_(const std::string &s) {
	if (s.empty())
		return false;

	size_t start = 0;
	if (s[0] == '+') {
		if (s.length() == 1)
			return false;
		start++;
	}

	for (size_t i = start; i < s.length(); i++) {
		if (!std::isdigit(s[i]))
			return false;
	}
	return true;
}
