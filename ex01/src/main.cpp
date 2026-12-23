/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 10:39:28 by us                #+#    #+#             */
/*   Updated: 2026/12/22 11:43:28 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "RPN.hpp"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cout << "Error: Wrong number of arguments "
            << "Usage: " << argv[0] << " <expression>\n";
        return 1;
    }

    RPN rpn;

    double value;
    if (!rpn.calculate(std::string(argv[1]), value))
    {
        std::cout << "Error" << std::endl;
        return 1;
    }
    std::cout << value << std::endl;
    return 0;
}