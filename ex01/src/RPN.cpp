/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 11:17:19 by us                #+#    #+#             */
/*   Updated: 2026/12/23 12:50:36 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "RPN.hpp"
# include <cctype>

RPN::RPN()
{
}

RPN::RPN(const RPN &other) : _stash(other._stash)
{
}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        _stash = other._stash;
    return *this;
}

RPN::~RPN()
{
}

bool RPN::_isSign(char c)
{
    return c == '*' || c == '+' || c == '-' || c == '/';
}

void RPN::_execute(char c) 
{ 
    double first = _stash.top();
    _stash.pop();
    
    double second = _stash.top();
    _stash.pop();
    
    double res = 0;
    
    switch (c)
    {
        case '+':
            res = second + first;
            break;
        case '-':
            res = second - first;
            break;
        case '*':
            res = second * first;
            break;
        case '/':
            res = second / first;
            break;
    }
    _stash.push(res);
}

bool RPN::calculate(const std::string &expression, double &result)
{
    _stash = std::stack<double>();

    for (std::string::size_type i = 0; i < expression.size(); i++)
    {
        unsigned char c = static_cast<unsigned char>(expression[i]);
        if (std::isspace(c))
            continue;
        if (std::isdigit(c))
            _stash.push(expression[i] - '0');
        else if (_isSign(expression[i]) && _stash.size() >= 2)
            _execute(expression[i]);
        else
            return false;
    }

    if (_stash.size() != 1)
        return false;
    result = _stash.top();
    return true;
}