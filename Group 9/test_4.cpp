#define CATCH_CONFIG_MAIN  
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "Presionparcial.hpp"
#include "Constante.hpp"

TEST_CASE( "Partial pressure of the system is computed", "[partial_pressure]" ) {

        SECTION( "test the constant and the number of particles" ) {
      
            REQUIRE_THAT(constante(2,398),Catch::Matchers::WithinAbs(-0.334088,0.0000001));

            double cons1=constante(2,398);

            REQUIRE(presion_parcial(2,cons) == 398); 


            REQUIRE_THAT(constante(21,384),Catch::Matchers::WithinAbs(-3.52903,0.000001));

            double cons2=constante(21,384);

            REQUIRE(presion_parcial(21,cons) == 384); 


            REQUIRE_THAT(constante(99,324),Catch::Matchers::WithinAbs(-17.1258,0.00001));

            double cons3=constante(99,324);

            REQUIRE(presion_parcial(99,cons) == 324); 


            REQUIRE_THAT(constante(251,132),Catch::Matchers::WithinAbs(-51.4049,0.00001));

            double cons4=constante(251,132);

            REQUIRE(presion_parcial(251,cons) == 132); 


            REQUIRE_THAT(constante(177,222),Catch::Matchers::WithinAbs(-32.7615,0.00001));

            double cons5=constante(177,222);

            REQUIRE(presion_parcial(177,cons) == 222); 

        }
       
}
