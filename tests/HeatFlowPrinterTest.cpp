#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/HeatFlowPrinter.hpp"

TEST_CASE("Empty sources and sinks") {
    std::map<int, float> empty;
    HeatFlowConfig config(50.0, 5, 0.1, empty);
    HeatFlow hf(config);
    HeatFlowPrinter printer(hf);

    std::string expected = "+------+------+------+------+------+\n"
                           "| 50.0 | 50.0 | 50.0 | 50.0 | 50.0 |\n"
                           "+------+------+------+------+------+\n";

    REQUIRE(printer.prettyPrint() == expected);
}

TEST_CASE("Single source") {
    std::map<int, float> sources = {{2, 100.0f}};
    HeatFlowConfig config(50.0f, 5, 0.1f, sources);
    HeatFlow hf(config);

    hf.tick();
    HeatFlowPrinter printer(hf);

    std::string expected = "+------+------+-------+------+------+\n"
                           "| 50.0 | 50.0 | 100.0 | 50.0 | 50.0 |\n"
                           "+------+------+-------+------+------+\n";

    REQUIRE(printer.prettyPrint() == expected);
}

TEST_CASE("Many sources") {
    std::map<int, float> sources = {{0, 100.0f}, {2, 100.0f}, {5, 100.0f}};
    HeatFlowConfig config(10.0f, 6, 0.1f, sources);
    HeatFlow hf(config);

    hf.tick();
    HeatFlowPrinter printer(hf);

    std::string expected = "+-------+------+-------+------+------+-------+\n"
                           "| 100.0 | 10.0 | 100.0 | 10.0 | 10.0 | 100.0 |\n"
                           "+-------+------+-------+------+------+-------+\n";

    REQUIRE(printer.prettyPrint() == expected);
}

TEST_CASE("Boundaries") {
    std::map<int, float> sources = {{0, 100.0f}, {3, 100.0f}};
    HeatFlowConfig config(10.0f, 4, 0.1f, sources);
    HeatFlow hf(config);

    hf.tick();
    hf.tick();
    hf.tick();

    HeatFlowPrinter printer(hf);

    std::string expected = "+-------+------+------+-------+\n"
                           "| 100.0 | 27.1 | 27.1 | 100.0 |\n"
                           "+-------+------+------+-------+\n";

    REQUIRE(printer.prettyPrint() == expected);
}

TEST_CASE("Sample") {
    std::map<int, float> sources = {{2, 234.0f}};
    HeatFlowConfig config(-34.0f, 5, 0.1f, sources);
    HeatFlow hf(config);

    hf.tick();
    hf.tick();
    hf.tick();

    HeatFlowPrinter printer(hf);

    std::string output = printer.prettyPrint();

    REQUIRE(output.find("234.0") != std::string::npos);

    REQUIRE(output.find("-34.0") != std::string::npos);

    REQUIRE(output.find("+") != std::string::npos);
    REQUIRE(output.find("|") != std::string::npos);
    REQUIRE(output.find("-") != std::string::npos);

    int pipeCount = 0;
    for (char c : output) {
        if (c == '|') pipeCount++;
    }
    REQUIRE(pipeCount == 6);
}