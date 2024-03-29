#include "entropy_prob.hpp"
#include <cmath>
#include <vector>


double probability(int state_index, std::vector<Particle> &parray, const int &nmolecules, const int &boxside, const int &latticesize)
{
    const int ncolumns = boxside / latticesize;
    const int box_area = std::pow(boxside, 2);
    const int cell_area = std::pow(latticesize, 2);
    const int ncells = box_area / cell_area; // also number of states
    std::vector<int> histo_counts(ncells, 0);

    for (auto &p : parray)
    {
        // check particle is inside the box
        if (p.x >= -boxside / 2 && p.x <= boxside / 2 && p.y >= -boxside / 2 && p.y <= boxside / 2)
        {
            int i_index = std::floor((p.x + boxside / 2) / latticesize);
            int j_index = std::floor((p.y + boxside / 2) / latticesize);
            // Consider the right border as inside the box
            if (p.x == boxside / 2)
            {
                i_index--;
            }
            // Consider the upper border as inside the box
            if (p.y == boxside / 2)
            {
                j_index--;
            }
            histo_counts[i_index * ncolumns + j_index]++;
        }
    }

    return (double)histo_counts[state_index] / nmolecules;
}


double entropy(std::vector<Particle> &parray, const int &nmolecules, const int &boxside, const int &latticesize)
{
    const int box_area = std::pow(boxside, 2.0);
    const int cell_area = std::pow(latticesize, 2.0);
    const int nstates = box_area / cell_area;
    double s = 0.0;

    for (int i = 0; i < nstates; i++)
    {
        double prob = probability(i, parray, nmolecules, boxside, latticesize);
        if (prob < 1.0e-3)
        {
            continue;
        }
        s += -prob * std::log(prob);
    }

    return s;
}
