/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 16:24:25 by cbotel            #+#    #+#             */
/*   Updated: 2026/02/04 13:29:59 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <iostream>
#include <exception>
#include <fstream>
#include <sstream>
#include <cstdlib> // for std::strtod

BitcoinExchange::BitcoinExchange() {
	this->loadDb_("assets/data.csv");
}
BitcoinExchange::BitcoinExchange(const std::string& dataFile) {
	this->loadDb_(dataFile);
}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) {
	*this = other;
}
BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
	if (this != &other) {
		this->db_ = other.db_; // std::map has built_in assignment operator
	}
	return *this;
}
BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDb_(const std::string& dataFile) {
	std::ifstream file(dataFile.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open database file.");

	std::string line;
	size_t lineCount = 0;
	bool headerFound = false;

	// --- FIND HEADER ---
	while (std::getline(file, line)) {
		lineCount++;

		if (line.empty() || line.find_first_not_of(" \t\r") == std::string::npos) {
			continue; // skip empty before header
		}
		if (line == "date,exchange_rate") { // first non-empty line MUST be header
			headerFound = true;
			break;
		}
		else { // content but not header -> invalid db
			throw std::runtime_error("Error: invalid database header format.");
		}
	}
	if (!headerFound)
		throw std::runtime_error("Error: database file is empty or missing header.");

	// --- LOAD CONTENT ---
	while (std::getline(file, line)) {
		lineCount++;
		// skip empty/whitespace lines & find comma
		if (line.empty() || line.find_first_not_of(" \t\r") == std::string::npos)
			continue;
		size_t delimPos = line.find(',');
		if (delimPos == std::string::npos || delimPos == 0 || delimPos == line.length() - 1) {
			std::cerr << "Invalid format in " << dataFile << ", line " << lineCount << ". Skipping line!" << std::endl;
			continue;
		}

		// extract date and rate as strings
		std::string date = line.substr(0, delimPos);
		std::string rateStr = line.substr(delimPos + 1);

		// check date
		if (!isValidDate_(date)) {
			std::cerr << "Invalid date in " << dataFile << ", line " << lineCount << ". Skipping line!" << std::endl;
			continue;
		}

		// convert rate
		char* end; // not initialized, strtod will overwrite to point to address in string (either \0 (end) or issue (not digit, not dot, not minus))
		// attempt conversion
		double rate = std::strtod(rateStr.c_str(), &end);
		// validation logic:
		// Condition A: (end == rateStr.c_str())
		// -> Means NO number was found at the start. Covers "abc", "", or "   ".
		// Condition B: (*end != '\0')
		// -> Means we found a number, but there is junk left over. Covers "100abc".
		if (end == rateStr.c_str() || *end != '\0') {
			std::cerr << "Invalid rate format in " << dataFile << ", line " << lineCount << ". Skipping!" << std::endl;
			continue;
		}
		if (rate < 0) {
			std::cerr << "Negative exchange rate in " << dataFile << ", line " << lineCount << ". Skipping!" << std::endl;
			continue;
		}
		// valid, insert into map
		db_[date] = rate;
	}
	file.close();

	// --- FINAL CHECK ---
	if (db_.empty())
		throw std::runtime_error("Error: header found but no valid data in database.");
}

void BitcoinExchange::process(const std::string& inputFile) {
	std::ifstream file(inputFile.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	std::string line;
	size_t lineCount = 0;
	bool headerFound = false;

	// --- FIND HEADER ---
	while (std::getline(file, line)) {
		lineCount++;

		if (line.empty() || line.find_first_not_of(" \t\r") == std::string::npos) {
			continue;
		}
		if (line == "date | value") {
			headerFound = true;
			break;
		}
		else {
			throw std::runtime_error("Error: invalid input header format.");
		}
	}
	if (!headerFound)
		throw std::runtime_error("Error: input file is empty or missing header.");

	// --- LOAD CONTENT ---
	while (std::getline(file, line)) {
		lineCount++;
		if (line.empty() || line.find_first_not_of(" \t\r") == std::string::npos)
			continue;
		size_t delimPos = line.find('|');
		if (delimPos == std::string::npos || delimPos == 0 || delimPos == line.length() - 1) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string date = line.substr(0, delimPos);
		std::string valueStr = line.substr(delimPos + 1);

		// TRIM STRINGS
		// remove trailing space from date
		if (!date.empty() && date[date.length() - 1] == ' ')
			date.erase(date.length() - 1);
		// remove leading space from value
		if (!valueStr.empty() && valueStr[0] == ' ')
			valueStr.erase(0,1);
		// VALIDATE DATE
		if (!isValidDate_(date)) {
			std::cerr << "Error: bad input => " << date << std::endl;
			continue;
		}
		// VALIDATE VALUE
		char* end;
		double value = std::strtod(valueStr.c_str(), &end);
		if (end == valueStr.c_str() || *end != '\0') {
			std::cerr << "Error: bad input => " << valueStr << std::endl;
			continue;
		}
		if (value < 0) {
			std::cerr << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000) {
			std::cerr << "Error: too large a number." << std::endl;
			continue;
		}
		// FIND RATE (lower_bound)
		std::map<std::string, double>::const_iterator it = db_.lower_bound(date); // look for first element that is >= date
		// date is older than oldest in db
		if (it == db_.begin() && it->first != date) {
			std::cerr << "Error: date too old, no data avilable => " << date << std::endl;
			continue;
		}
		// we are at end (date newer than newest db entry)
		// or we found date > requested date
		// use previous date
		if (it == db_.end() || it->first != date)
			it--;
		// CALCULATE and print "date => value = result"
		double result = value * it->second;
		std::cout << date << " => " << value << " = " << result << std::endl;
	}
}

bool BitcoinExchange::isLeapYear_ (const int year) {
	return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

bool BitcoinExchange::isValidDate_(const std::string& date) {
	if (date.length() != 10)
		return false;

	std::stringstream strstr(date);
	int year, month, day;
	char dash1, dash2;

	if (!(strstr >> year >> dash1 >> month >> dash2 >> day)) // check for format, if failed -> wrong type;
		return false;
	if (dash1 != '-' || dash2 != '-' || !strstr.eof()) // check if delims are dashes or not right length (e.g.2042-12-1a)
		return false;

	if (month < 1 || month > 12)
		return false;

	int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (isLeapYear_(year))
		daysInMonth[1] = 29;

	if (day < 1 || day > daysInMonth[month - 1])
		return false;

	return true;
}

// Alternative approach, less C++ style, might be a fraction faster
/* bool isValidDateFormat(const std::string& date) {
	// validate format: YYYY-MM-DD
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	return true;
}

bool isValidDateDigit (const std::string& date) {
	for (size_t i = 0; i < date.length(); i++) {
		if (i == 4 || i == 7)
			continue; // skip '-'
		if (!std::isdigit(date[i]))
			return false;
	}
	return true;
}

bool isValidDate (const std::string& date) {
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12)
		return false;

	int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (isLeapYear(year))
		daysInMonth[1] = 29;

	if (day < 1 || day > daysInMonth[month - 1])
		return false;

	return true;
} */
