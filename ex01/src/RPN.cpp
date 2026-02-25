/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:05:29 by cbotel            #+#    #+#             */
/*   Updated: 2026/02/04 13:30:56 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <stack>
#include <iostream>
#include <stdexcept> // for runtime_error
#include <cctype> // for isdigit, isspace
#include <sstream> // for error message building

void RPN::calculate(const std::string& expression) {
	std::stack<double> stack;

	if (expression.empty() || expression.find_first_not_of(" \t\n\r\f\v") == std::string::npos)
		throw std::runtime_error("Error: empty expression.");

	for (size_t i = 0; i < expression.length(); ++i) {
		char c = expression[i];

		if (std::isspace(c))
			continue;
		else if (std::isdigit(c))
			stack.push(static_cast<double>(c - '0')); // covert char to int, cast to double, push to stack
		else if (c == '+' || c == '-' || c == '*' || c == '/') {
			if (stack.size() < 2)
				throw std::runtime_error("Error: not enough operands or term malformed.");
			// pop order matters, first is right hand side (b)
			double b = stack.top();
			stack.pop();
			double a = stack.top();
			stack.pop();

			double result = 0.0;
			switch (c) {
				case '+': result = a + b; break;
				case '-': result = a - b; break;
				case '*': result = a * b; break;
				case '/':
					if (b == 0)
						throw std::runtime_error("Error: division by 0 not possible.");
					result = a / b;
					break;
			}
			stack.push(result);
		}
		// handle tokens neither digits nor operators
		else {
			std::stringstream msg;
			msg << "Error: '" << c << "' is not valid.";
			throw std::runtime_error(msg.str());
		}
	}
	if (stack.size() != 1)
		throw std::runtime_error("Error: too many operands or term malformed.");
	std::cout << stack.top() << std::endl;
}

