#include <iostream>

#include "src/HeatFlowConfig.hpp"
#include "src/HeatFlow.hpp"
#include "src/HeatFlowPrinter.hpp"

int main() {
  std::map<int, float> sourcesAndSinks;
  sourcesAndSinks[0] = 100.0;
  float initialTemperature = 10;
  int numberOfSections = 5;
  float K = 0.1;

  HeatFlowConfig config(initialTemperature, numberOfSections, K, sourcesAndSinks);
  HeatFlow flow(config);
  HeatFlowPrinter printer(flow);

  printer.prettyPrint();

  flow.tick();
  printer.prettyPrint();

  // Prints out:
  // +------+------+------+------+------+
  // | 100  |  10  |  10  |  10  |  10  |
  // +------+------+------+------+------+

  flow.tick();
  printer.prettyPrint();

  // Prints out:
  // +------+------+------+------+------+
  // | 100  |  19  |  10  |  10  |  10  |
  // +------+------+------+------+------+

  flow.tick();
  printer.prettyPrint();

  // Prints out:
  // +------+--------+--------+------+------+
  // | 100  |  26.2  |  10.9  |  10  |  10  |
  // +------+--------+--------+------+------+
}