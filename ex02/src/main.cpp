/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 14:52:46 by us                #+#    #+#             */
/*   Updated: 2026/12/24 16:43:18 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <string>


std::vector<int> get_tests_value(int n)
{
    std::vector<int>tmp; //creates a temporary vector
    
    for(int i = n; i > 0; --i)
    {
        tmp.push_back(i);
    }
    return tmp; //vector containing numbers in descending order. 
}


void run_test()
{
    for (int i = 1; i < 1000; i++)
    {
        try
        {
            PmergeMe pm(get_tests_value[i]);
            
            pm.runSorting();
            if (!pm.isSorted())
            {
                std::cout << "Value not sorted i: " << i << std::endl;
            }
        }
        catch(const std::exception& e)
        // Catches standard exceptions thrown during testing.
        {
            std::cerr << "Error i: []" << i << "] " << e.what() << '\n';
            // Prints the failing test size and exception message.
        }
    }    
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << " Error: Wrong number of arguments."
            << "Usage: " << argv[0] << "[values]\n";
        
            return 0;
    }
    if (std::string(argv[1]) == "--test")
        run_test();
    else
        auto values = parseValues(argv + 1, argc - 1); // Reads input numbers.
        run(values);     
}