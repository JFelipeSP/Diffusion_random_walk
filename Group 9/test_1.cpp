#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"
#include "entropy_prob.hpp"
#include "Particle.hpp"
#include <cmath>

TEST_CASE("All molecules stay within boundaries after movement")
{
    const int BOXSIDE = 200;
    const double STEP_SIZE = 1.0;
    const int NMOLECULES = 400;
    const int LATTICESIZE = 20;
    const int NITERATIONS = 1000000;
    const int SEED = 0;

    std::vector<Particle> bodies;
    bodies.resize(NMOLECULES);
    std::mt19937 gen(SEED);

    for (int ii = 0; ii < NITERATIONS; ii += 83)
    {

        for (auto &molecule : bodies)
        {
            molecule.move(gen, STEP_SIZE, BOXSIDE);

            REQUIRE(molecule.x >= -BOXSIDE / 2);
            REQUIRE(molecule.x <= BOXSIDE / 2);
            REQUIRE(molecule.y >= -BOXSIDE / 2);
            REQUIRE(molecule.y <= BOXSIDE / 2);
        }
    }
}

TEST_CASE("Calculated histogram indexes are within boundaries")
{
    const int BOXSIDE = 200;
    const double STEP_SIZE = 1.0;
    const int NMOLECULES = 400;
    const int LATTICESIZE = 20;
    const int NITERATIONS = 1000000;
    const int SEED = 0;
    const int ncolumns = BOXSIDE / LATTICESIZE;

    std::vector<Particle> bodies;
    bodies.resize(NMOLECULES);
    std::mt19937 gen(SEED);

    for (int ii = 0; ii < NITERATIONS; ii += 83)
    {

        for (auto &molecule : bodies)
        {
            molecule.move(gen, STEP_SIZE, BOXSIDE);

            int i_index = std::floor((molecule.x + BOXSIDE / 2.0) / LATTICESIZE);
            int j_index = std::floor((molecule.y + BOXSIDE / 2.0) / LATTICESIZE);
            if (molecule.x == BOXSIDE / 2) {i_index--;}
            if (molecule.y == BOXSIDE / 2) {j_index--;}

            REQUIRE(i_index >= 0);
            REQUIRE(i_index < ncolumns);
            REQUIRE(j_index >= 0);
            REQUIRE(j_index < ncolumns);
        }
    }
}

TEST_CASE("Entropy stabilizes after equilibrium")
{
    const int BOXSIDE = 200;
    const double STEP_SIZE = 1.0;
    const int NMOLECULES = 400;
    const int LATTICESIZE = 20;
    const int NITERATIONS = 1000000;
    const int SEED = 0;

    std::vector<Particle> bodies;
    bodies.resize(NMOLECULES);
    std::mt19937 gen(SEED);

    for (int ii = 0; ii < NITERATIONS; ii += 83)
    {
        for (auto &molecule : bodies)
        {
            molecule.move(gen, STEP_SIZE, BOXSIDE);
        }
        if (ii > 600000)
        {
            CHECK(entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE) > 4.3);
            CHECK(entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE) < 4.6);
        }
        
    }
}
