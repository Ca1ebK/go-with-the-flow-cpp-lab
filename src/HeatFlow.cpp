#include "HeatFlow.hpp"

void HeatFlow::tick() {

  // Insert sources and sinks on the first tick
  if (t == 0) {
    for (auto &[index, temp] : config.getSourcesAndSinks()) {
      rod[index] = temp;
    }
  }

  else {
    // K value
    const float K = config.getK();

    // Make a copy of the "old" rod
    const std::vector<float> old_rod = rod;

    for (std::size_t i = 1; i < rod.size() - 1; i++) {
      if (config.getSourcesAndSinks().contains(i)) { // skip sinks and sources
        continue;
      }
      // else if (i == 0) { // handle beginning of rod
      //   rod[i] = old_rod[i] + K * (old_rod[i + 1] - 2 * old_rod[i] + old_rod.back());
      //  }
      // else if (i == rod.size() - 1) { // handle end of rod
      //   rod[i] = old_rod[i] + K * (old_rod[0] - 2 * old_rod[i] + old_rod[i - 1]);
      // }
      else {
        rod[i] = old_rod[i] + K * (old_rod[i + 1] - 2 * old_rod[i] + old_rod[i - 1]);
      }
    }
  }

  // Increment time stamp
  t += 1;
}

const std::vector<float>& HeatFlow::getRod() {
  return rod;
}

const HeatFlowConfig& HeatFlow::getConfig() {
  return config;
}