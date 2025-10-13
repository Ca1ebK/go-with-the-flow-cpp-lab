#pragma once
#include <map>
#include <vector>

class HeatFlowConfig {
    private:
      float initialTemperature;
      int numberOfSections;
      float K;
      std::map<int, float> sourcesAndSinks;
      std::vector<float> initialRod;

    public:
      HeatFlowConfig(const float initialTemperature, const int numberOfSections,
                     const float K, const std::map<int, float>& sourcesAndSinks)
          : initialTemperature(initialTemperature),
            numberOfSections(numberOfSections),
            K(K),
            sourcesAndSinks(sourcesAndSinks),
            initialRod(numberOfSections, initialTemperature) {}

      // nodiscard indicates that the return value shouldn't be ignored
      [[nodiscard]] float getInitialTemperature() const;

      [[nodiscard]] int getNumberOfSections() const;

      [[nodiscard]] float getK() const;

      [[nodiscard]] const std::map<int, float>& getSourcesAndSinks() const;

      [[nodiscard]] const std::vector<float>& getInitialRod() const;
};
