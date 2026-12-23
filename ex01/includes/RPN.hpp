/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 11:18:20 by us                #+#    #+#             */
/*   Updated: 2026/12/23 12:49:05 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

# include <stack>
# include <string>

# include <iostream>

class RPN
{
    private:
        std::stack <double> _stash;
        
        bool _isSign(char c);
        void _execute(char c);
    
    public:
        bool calculate(const std::string &expression, double &result);
        RPN();
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN();
};

#endif