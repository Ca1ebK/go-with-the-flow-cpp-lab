#pragma once
#include <string>
#include <iomanip>
#include "HeatFlow.hpp"
#include <iostream>

class HeatFlowPrinter {
    private:
      HeatFlow& hf;

    public:
      explicit HeatFlowPrinter(HeatFlow& HeatFlow) : hf(HeatFlow) {}

      std::string prettyPrint();

};

