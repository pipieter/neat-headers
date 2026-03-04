#define NEAT_APPROX_IMPLEMENTATION
#include <neat/approx.hpp>
#include <neat/test.hpp>

using neat::approx::approx;

void test_approx_number() {
    NEAT_TEST_ASSERT(0.3 != 0.1 + 0.2);  // On most systems, this is not equal due to floating point errors
    NEAT_TEST_ASSERT(0.3 == approx(0.1 + 0.2));
    NEAT_TEST_ASSERT(approx(0.1 + 0.2) == 0.3);
    
    NEAT_TEST_ASSERT(0.5 == approx(0.5));
    NEAT_TEST_ASSERT(0.500001 == approx(0.5, 1e-4));
    NEAT_TEST_ASSERT(0.500001 != approx(0.5, 1e-8));
}

void test_approx_string() {
    NEAT_TEST_ASSERT("i love dogs" != approx("cats"));
    NEAT_TEST_ASSERT("cats" != approx("i love dogs"));
    NEAT_TEST_ASSERT("i love dogs" == approx("i love dogs"));
    NEAT_TEST_ASSERT("I LOVE DOGS" != approx("i love dogs"));
    NEAT_TEST_ASSERT("I LOVE DOGS" == approx("i love dogs", false));

    NEAT_TEST_ASSERT("i love dogs" != approx("i love cats", false, 0.05));
    NEAT_TEST_ASSERT("i love dogs" == approx("i love cats", false, 0.20));
}

int main() {
    NEAT_TEST_RUN(test_approx_number);
    NEAT_TEST_RUN(test_approx_string);

    NEAT_TEST_PRINT_STATS();
}