#include "HeatFlowConfig.hpp"

float HeatFlowConfig::getInitialTemperature() const {
    return initialTemperature;
}

int HeatFlowConfig::getNumberOfSections() const {
    return numberOfSections;
}

float HeatFlowConfig::getK() const {
    return K;
}

const std::map<int, float>& HeatFlowConfig::getSourcesAndSinks() const {
    return sourcesAndSinks;
}

const std::vector<float>& HeatFlowConfig::getInitialRod() const {
    return initialRod;
}