/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: us <us@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 16:08:47 by us                #+#    #+#             */
/*   Updated: 2026/12/24 16:43:31 by us               ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

template <typename _Seq>
void PmergeMe <_Seq>::runSorting()
{
    
}

template <typename _Seq>
void PmergeMe <_Seq>::runSorting()
{
    _sortVector(1);
}

template class PmergeMe<std::vector<int>>;
template class PmergeMe<std::deque<int>>;
