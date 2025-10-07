#include <string>
#include "heat_flow.hpp"

class HeatFlowPrinter {
    private:
      HeatFlow& hf;

    public:
      HeatFlowPrinter(HeatFlow& heat_flow) : hf(heat_flow) {}

      std::string pretty_print();

};

