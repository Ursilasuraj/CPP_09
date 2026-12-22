/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 11:17:19 by us                #+#    #+#             */
/*   Updated: 2026/12/22 14:14:58 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "RPN.hpp"


std::optional <double> RPN::calculate(std::string input)
{
    for (int i = 0; input[i]; i++)
    if (std::isspace (input[i]))
        continue;
    else if (std::isdigit(input[i]))
        _stash.push(input[i] - '0');
    else if (std::isSign(input[i]) && _stash.size() >= 2)
        _execute(input[i]);
    else
        return  std::nullopt;
    if (_stash.size() != 1)
        return (nullopt);
    return _stash.top();
}