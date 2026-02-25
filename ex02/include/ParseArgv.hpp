/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ParseArgv.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 13:55:14 by cbotel            #+#    #+#             */
/*   Updated: 2026/01/27 14:06:24 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSEARGV_HPP
# define PARSEARGV_HPP

# include <vector>
# include <string>
# include <iostream>
# include <sstream>
# include <climits>
# include <cstdlib>

class ParseArgv {
	public:
		static std::vector<int> parseArgv(int argc, char* argv[]);

	private:
		ParseArgv();
		ParseArgv(const ParseArgv& other);
		ParseArgv& operator=(const ParseArgv& other);
		~ParseArgv();

		static bool isPositiveInt_(const std::string &s);
};

#endif
