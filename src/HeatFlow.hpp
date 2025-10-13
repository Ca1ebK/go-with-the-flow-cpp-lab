#pragma once
#include <vector>
#include "HeatFlowConfig.hpp"

class HeatFlow {
  private:
    HeatFlowConfig config;
    std::vector<float> rod;
    int t;

  public:
    explicit HeatFlow(const HeatFlowConfig& config) : config(config), rod(config.getInitialRod()), t(0) {}
    void tick();
    const std::vector<float>& getRod();
    const HeatFlowConfig& getConfig();
};

