/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:07:35 by us                #+#    #+#             */
/*   Updated: 2026/12/16 16:09:53 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
    private:
        std::map<std::string, double> _rates;

        static std::string trim(const std::string &s);
        static bool isValidDate(const std::string &date);
        static bool parseNumber(const std::string &s, double &out);
        void loadDatabase(const std::string &path);
        bool getRate(const std::string &date, double &rate) const;
        void processLine(const std::string &line) const;

    public:
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        void processInput(const std::string &filename);
};

#endif