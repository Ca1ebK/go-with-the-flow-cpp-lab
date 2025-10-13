#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/HeatFlow.hpp"

TEST_CASE("Empty sources and sinks") {
    std::map<int, float> empty;
    HeatFlowConfig config(50.0, 5, 0.1, empty);
    HeatFlow hf(config);

    // Initial rod should all be 50.0
    auto rod = hf.getRod();
    REQUIRE(rod.size() == 5);
    for (float temp : rod) {
        REQUIRE(temp == 50.0);
    }
}

TEST_CASE("Single source") {
    std::map<int, float> sources = {{2, 100.0f}};
    HeatFlowConfig config(50.0f, 5, 0.1f, sources);
    HeatFlow hf(config);

    // After first tick, source should be set
    hf.tick();
    auto rod = hf.getRod();
    REQUIRE(rod[2] == 100.0f);
}

TEST_CASE("Many sources") {
    std::map<int, float> sources = {{0, 100.0f}, {2, 100.0F}, {5, 100.0f}};
    HeatFlowConfig config(10.0f, 6, 0.1f, sources);
    HeatFlow hf(config);

    // After first tick, source should be set
    hf.tick();
    auto rod = hf.getRod();
    REQUIRE(rod[0] == 100.0f);
    REQUIRE(rod[1] == 10.0f);
    REQUIRE(rod[2] == 100.0f);
    REQUIRE(rod[3] == 10.0f);
    REQUIRE(rod[4] == 10.0f);
    REQUIRE(rod[5] == 100.0f);
}

TEST_CASE("Boundaries") {
    std::map<int, float> sources = {{0, 100.0f}, {3, 100.0f}};
    HeatFlowConfig config(10.0f, 4, 0.1f, sources);
    HeatFlow hf(config);

    hf.tick();
    hf.tick();
    hf.tick();

    auto rod = hf.getRod();
    REQUIRE(rod[0] == 100.0f);
    REQUIRE(rod[1] == 27.1f);
    REQUIRE(rod[2] == 27.1f);
    REQUIRE(rod[3] == 100.0f);
}


TEST_CASE("Sample") {
    std::map<int, float> sources = {{2, 234.0f}};
    HeatFlowConfig config(-34.0f, 5, 0.1f, sources);
    HeatFlow hf(config);

    hf.tick();
    hf.tick();
    hf.tick();

    auto rod = hf.getRod();

    REQUIRE(rod[2] == 234.0f);

    REQUIRE(rod[1] > -34.0f);
    REQUIRE(rod[3] > -34.0f);

    REQUIRE(rod[0] == -34.0f);
    REQUIRE(rod[4] == -34.0f);

    REQUIRE(rod[1] > rod[0]);
    REQUIRE(rod[3] > rod[4]);

    REQUIRE(rod[1] == rod[3]);
    REQUIRE(rod[0] == rod[4]);

    REQUIRE(rod[0] < 234.0f);
    REQUIRE(rod[1] < 234.0f);
    REQUIRE(rod[3] < 234.0f);
    REQUIRE(rod[4] < 234.0f);
}