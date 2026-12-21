/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:07:04 by us                #+#    #+#             */
/*   Updated: 2026/12/21 12:09:58 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <fstream>
#include <stdexcept>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <string>


BitcoinExchange::BitcoinExchange() { loadDatabase("data.csv"); }

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        _rates = other._rates;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::trim(const std::string &s)
{
    std::string::size_type start = s.find_first_not_of(" \t\r");
    if (start == std::string::npos)
        return "";
    std::string::size_type end = s.find_last_not_of(" \t\r");
    return s.substr(start, end - start + 1);
}

bool BitcoinExchange::isValidDate(const std::string &date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for(int i = 0; i < 10; i++)
        if (i != 4  && i != 7 && !std::isdigit(static_cast<unsigned char>(date[i])))
            return false;

    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12 || day < 1)
        return false;
    int daysIn[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0; //2012, 1900:no, 2000:yes
    if (month == 2 && leap)
        return day <= 29;
    return day <= daysIn[month - 1];
}

bool BitcoinExchange::parseNumber(const std::string &s, double &out)
{
    if(s.empty())
        return false;
    for (std::string::size_type i = 0; i < s.size(); i++)
        if(!std::isdigit(static_cast<unsigned char>(s[i])) 
            && s[i] != '.' && s[i] != '-' && s[i] != '+')
        return false;
    char *end;
    out = std::strtod(s.c_str(), &end);
    return (end != s.c_str() && *end == '\0');   
}

void BitcoinExchange::loadDatabase(const std::string &path)
{
    std::ifstream file(path.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: could not open database.");

    std::string line;
    std::getline(file, line);                       // skip "date,exchange_rate"
    while (std::getline(file, line))
    {
        std::string::size_type comma = line.find(',');
        if (comma == std::string::npos)
            continue;
        std::string date = trim(line.substr(0, comma));
        double rate;
        if (isValidDate(date) && parseNumber(trim(line.substr(comma + 1)), rate))
            _rates[date] = rate;
    }
    if (_rates.empty())
        throw std::runtime_error("Error: database is empty.");
}

bool BitcoinExchange::getRate(const std::string &date, double &rate) const
{
    std::map<std::string, double>::const_iterator it = _rates.lower_bound(date);

    if (it != _rates.end() && it->first == date)
    {
        rate = it->second;
        return true;
    }
    if (it == _rates.begin())
        return false;
    --it;
    rate = it->second;
        return true;
}

void BitcoinExchange::processLine(const std::string &line) const
{
    if (trim(line).empty())
        return;
    
    std::string::size_type sep = line.find(" | ");
    if (sep == std::string::npos)
    {
        std::cout << "Error: no seperator found => " << line << std::endl;
        return;
    }
    std::string date = trim(line.substr(0, sep));
    std::string valueStr = trim(line.substr(sep + 3));

    double value;
    if (!isValidDate(date) || !parseNumber(valueStr, value))
    {
        std::cout << "Error: Format incorrect " << line << std::endl;
        return;
    }
    
    if (value < 0)
    {
        std::cout << "Error not a positive number" << std::endl;
        return;
    }
    
    if (value > 1000)
    {
        std::cout << "Error too large a number" << std::endl;
        return;
    }
    
    double rate;
    if (!getRate(date, rate))
    {
        std::cout << "Error in rates " << line  << std::endl;
        return;
    }
    std::cout << date << " => " << value << " = " << value * rate << std::endl;
}

void BitcoinExchange::processInput(const std::string &filename)
{
   std::ifstream file(filename.c_str());
   if (!file.is_open()) 
        throw std::runtime_error("Error: could not open file.");

    std::string line;
    if (std::getline(file, line) && trim(line) != "date | value")
        processLine(line);
    while (std::getline(file, line))
        processLine(line);
}
